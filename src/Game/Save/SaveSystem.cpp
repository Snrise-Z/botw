#include "Game/Save/SaveSystem.h"

#include <codec/seadHashCRC32.h>

#include "Game/AOC/aocHardModeManager.h"
#include "Game/E3Mgr.h"
#include "Game/PauseCtrl.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtCommonFlags.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSaveMgr.h"
#include "KingSystem/GameData/gdtSpecialFlagNames.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/GameData/gdtTriggerParam.h"
#include "KingSystem/System/PlayReportMgr.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ui {
void resetSaveState();
s32 getSaveState();
const u8* getCaptureJpegBuffer();
s32 getCaptureJpegSize();
bool isSelectedRuneEqualToItemType(s32 type, const void* arg = nullptr);
bool return0();
}  // namespace uking::ui

namespace ksys::ui {
void showLoadSaveIcon_0(bool enabled);
}  // namespace ksys::ui

namespace uking {
bool gameSceneHasStageBinder();
bool isStageSelectState();
bool gameSceneStartedBgProcessingAndNotFinished();
}  // namespace uking

namespace uking {

// Map name returned while the map is the title screen or is still being loaded.
static sead::FixedSafeString<32> sDefaultMapName("MainField");
static sead::FixedSafeString<32> sTitleMenu("TitleMenu");

SEAD_SINGLETON_DISPOSER_IMPL(SaveSystem)

// NON_MATCHING: register allocation, the stack frame and the placement of local temporaries
// differ from the original. The logic and every inlined TriggerParam and string-copy sequence are
// the same.
void SaveSystem::updateSaveSlotInfoOnSave(ksys::gdt::Manager::ResetEvent* event) {
    if (!(mFlags1a50 & 0x600))
        return;

    if (static_cast<u32>(mState) - static_cast<u32>(State::SaveTrackBlock) < 2)
        return;

    if (mState == State::GameClearSave) {
        if (mFlags38 & 1) {
            const s32 idx = static_cast<u32>(mSaveSlotNumber) < 8 ? mSaveSlotNumber : 0;
            if (mSaveSlotInfo[idx].mIsValid) {
                mSaveSlotInfo[idx].mIsGameClear = ksys::gdt::getFlag_GameClear(false);
                if (mFlags1a50 & 0x4000)
                    mSaveSlotInfo[idx].mIsAutoSave = true;
            }
        }
        mFlags1a50 &= 0xbdff;
        return;
    }

    if (!event->param)
        return;

    if ((mFlags38 & 1) && (mFlags1a50 & 0x400)) {
        if (!(mFlags1a50 & 0x180)) {
            s32 value = 0;
            for (s32 i = 0; i < 0x30; ++i) {
                const bool ok = event->param->getS32(&value, "AlbumPictureIndex", i, false, false);
                const s32 idx = static_cast<u32>(mSaveSlotNumber) < 8 ? mSaveSlotNumber : 0;
                mSaveSlotInfo[idx].mPictureIndices[i] = ok ? value : -1;
            }
        }
    } else if ((mFlags1a50 & 0x380) == 0x200) {
        sead::DateTime date_time(0);
        date_time.setNow();
        const u64 unix_time = date_time.getUnixTime();

        event->param->setS32(static_cast<s32>(unix_time >> 32),
                             ksys::gdt::flagname::LastSaveTime_Upper(), false, true, false);
        event->param->setS32(static_cast<s32>(unix_time), ksys::gdt::flagname::LastSaveTime_Lower(),
                             false, true, false);

        const bool is_auto = static_cast<u32>(mState) - static_cast<u32>(State::AutoSaveStart) < 4;
        event->param->setBool(is_auto, ksys::gdt::flagname::IsSaveByAuto(), false, true, false);

        const char* location_name;
        event->param->getStr256(&location_name, ksys::gdt::flagname::SaveLocationName(), false,
                                true);
        const char* district_name;
        event->param->getStr256(&district_name, ksys::gdt::flagname::SaveDistrictName(), false,
                                true);

        const s32 idx = static_cast<u32>(mSaveSlotNumber) < 8 ? mSaveSlotNumber : 0;
        event->param->setS32(mSaveSlotInfo[idx].mInfoNumber, ksys::gdt::flagname::CaptionPictSize(),
                             false, true, false);

        bool hard_mode = false;
        if (auto* hm = aoc::HardModeManager::instance())
            hard_mode = hm->checkFlag(aoc::HardModeManager::Flag::EnableHardMode);
        event->param->setBool(hard_mode, ksys::gdt::flagname::AoC_HardMode_Enabled(), false, true,
                              false);

        if (mFlags38 & 1) {
            auto& slot = mSaveSlotInfo[idx];
            slot.mDateTime = date_time;
            slot.mIsValid = true;
            slot.mSlotNumber = mSaveSlotNumber;
            slot.mIsAutoSave = is_auto;
            slot.mIsAmiiboItem = ksys::gdt::getFlag_IsGet_Obj_AmiiboItem(false);
            slot.mIsGameClear = ksys::gdt::getFlag_GameClear(false);
            if (location_name)
                slot.mStr0c0 = location_name;
            if (district_name)
                slot.mStr1d8 = district_name;
            slot.mIsHardMode = hard_mode;
        }

        if (mFlags38 & 0x20)
            loadOptions(true);
        if (!(mFlags38 & 0x4))
            mFlags38 |= 0x4;
        mFlags38 |= hard_mode ? 0x10 : 0x8;
    }

    mFlags1a50 &= 0xf9ff;
    const char* map_type;
    event->param->getStr(&map_type, "PlayerSavePosMapType", false, false);
}

void SaveSystem::gdmResetCallback2(ksys::gdt::Manager::ResetEvent* event) {
    if (mState == State::ResetGameData || mState == State::WaitForGameDataReset)
        return;

    mState = State::ResetGameData;

    if (!ksys::gdt::Manager::instance())
        return;

    mResetSlot2.release();
}

void SaveSystem::newDayCallback(const ksys::world::TimeMgr::NewDayEvent& event) {
    auto* mgr = ksys::gdt::Manager::instance();
    if (!mgr)
        return;

    mgr->mBitFlags.set(ksys::gdt::Manager::BitFlag::RequestResetFlags);
    mgr->mResetFlags.set(ksys::gdt::Manager::ResetFlag::ResetAtMidnight);
}

// NON_MATCHING: clang emits two conditional branches instead of a single combined conditional
// compare for the `mState == WriteSaveSlot || mState == AutoSaveWrite` check.
void SaveSystem::callback(ksys::gdt::Manager::ResetEvent* event) {
    if (mState <= State::SaveTrackBlockNext) {
        if ((1u << static_cast<u32>(mState)) & 0x3030c000)
            return;

        if ((1u << static_cast<u32>(mState)) & 0x804) {
            mIsAutoSave = mState == State::AutoSaveWrite;
            mState = State::SaveTrackBlock;
            return;
        }

        if (mState == State::AutoSaveDone) {
            ui::resetSaveState();
            ksys::ui::showLoadSaveIcon_0(false);
        }
    }

    if (mState == State::WriteSaveSlot || mState == State::AutoSaveWrite)
        return;

    mIsSaveDisabled = false;
    mState = State::Idle;

    if (auto* mgr = ksys::gdt::SaveMgr::instance())
        mgr->__auto3();

    if (auto* mgr = ksys::gdt::Manager::instance())
        mgr->mBitFlags.reset(ksys::gdt::Manager::BitFlag::SavingSaveData);

    mFlags1a50 &= 0xbe7f;
}

void SaveSystem::finishLoadCb(ksys::gdt::Manager::ResetEvent* event) {
    if (static_cast<u32>(mState) <= 0x28 && ((1ull << static_cast<u32>(mState)) & 0x1810cc000c0ull))
        return;

    mState = State::ResetGameData;
    loadAlbumPictureIndicesForSlot(mSaveSlotNumber);

    bool setAmiiboFlags = false;
    if (auto* e3 = E3Mgr::instance()) {
        if (e3->isDemoMode0AndNotStageSelect()) {
            setAmiiboFlags = true;
        } else if ((e3 = E3Mgr::instance()) &&
                   // getDemoStage() is called for its side effect; its result is unused.
                   (e3->getDemoStage(), e3->isDemoMode2AndNotStageSelect())) {
            setAmiiboFlags = true;
        }
    }

    if (setAmiiboFlags) {
        ksys::gdt::setFlag_AmiiboItemOnOff(true, false);
        ksys::gdt::setFlag_IsGet_Obj_AmiiboItem(true, false);
    }

    if (ksys::gdt::getFlag_LastBossGanonBeastGenerateFlag(false)) {
        if (auto* mgr = ksys::gdt::Manager::instance()) {
            mgr->setBoolNoCheck(true, "SaveProhibition");
            mgr->setBoolNoCheck(true, "WarpProhibition");
            mgr->setBoolNoCheck(true, "KillTimeProhibition");
            mgr->setBoolNoCheck(true, "EnterDungeonProhibition");
        }
    } else if (auto* mgr = ksys::gdt::Manager::instance()) {
        mgr->mBitFlags.reset(ksys::gdt::Manager::BitFlag::KeepRetryBuffer);
        mgr->destroyRetryBuffer();
    }

    if (!ksys::gdt::getFlag_IsPlayed_Demo102_0(false))
        ksys::gdt::setFlag_IsPlayed_Demo102_0(true, false);

    if (auto* mgr = ksys::gdt::Manager::instance())
        mgr->startSyncOnLoadEnd();

    mPlayTime = static_cast<f32>(mPlayTimeSeconds);
    mFlags1a50 = static_cast<u16>((mFlags1a50 & ~0xc) | 0x4);
}

void SaveSystem::gdmResetCallback(ksys::gdt::Manager::ResetEvent* event) {
    auto* mgr = ksys::gdt::Manager::instance();
    if (!mgr)
        return;

    if (!(E3Mgr::instance() && E3Mgr::instance()->isDemoMode()) && mOptionsValid) {
        ksys::gdt::setFlag_BalloonTextOnOff(mBalloonTextOnOff, false);
        ksys::gdt::setFlag_CameraUpDownReverse(mCameraUpDownReverse, false);
        ksys::gdt::setFlag_CameraRLReverse(mCameraRLReverse, false);
        ksys::gdt::setFlag_TextRubyOnOff(mTextRubyOnOff, false);
        ksys::gdt::setFlag_JumpButtonChange(mJumpButtonChange, false);
        ksys::gdt::setFlag_StickSensitivity(mStickSensitivity, false);
        ksys::gdt::setFlag_GyroOnOff(mGyroOnOff, false);
        ksys::gdt::setFlag_MiniMapDirection(mMiniMapDirection, false);
        ksys::gdt::setFlag_AmiiboItemOnOff(mAmiiboItemOnOff, false);
        ksys::gdt::setFlag_MainScreenOnOff(mMainScreenOnOff, false);
        ksys::gdt::setFlag_TextWindowChange(mTextWindowChange, false);
        ksys::gdt::setFlag_VoiceLanguage(mVoiceLanguage, false);
        ksys::gdt::setFlag_PlayReport_AllPlayTime(mPlayReportAllPlayTime, false);
        ksys::gdt::setFlag_TrackBlockFileNumber(mTrackBlockFileNumber, false);
        ksys::gdt::setFlag_Option_LatestAoCVerPlayed(mOptionLatestAoCVerPlayed, false);
        ksys::gdt::setFlag_IsLastPlayHardMode(mIsLastPlayHardMode, false);
        ksys::gdt::setFlag_TrackBlockFileNumber_Hard(mTrackBlockFileNumberHard, false);
        ksys::gdt::setFlag_PlayReport_AudioChannel_Mono(mAudioChannelMono, false);
        ksys::gdt::setFlag_PlayReport_AudioChannel_Stereo(mAudioChannelStereo, false);
        ksys::gdt::setFlag_PlayReport_AudioChannel_5_1ch(mAudioChannel5_1ch, false);
        ksys::gdt::setFlag_PlayReport_AudioChannel_Other(mAudioChannelOther, false);
        ksys::gdt::setFlag_NexLastUploadSaveDataTime(mNexLastUploadSaveDataTime, false);
        ksys::gdt::setFlag_NexLastUploadTrackBlockTime(mNexLastUploadTrackBlockTime, false);
        ksys::gdt::setFlag_NexLastUploadTrackBlockHardIndex(mNexLastUploadTrackBlockHardIndex,
                                                            false);
        ksys::gdt::setFlag_NexLastUploadTrackBlockIndex(mNexLastUploadTrackBlockIndex, false);
        ksys::gdt::setFlag_NexUniqueID_Upper(mNexUniqueIDUpper, false);
        ksys::gdt::setFlag_NexUniqueID_Lower(mNexUniqueIDLower, false);
        ksys::gdt::setFlag_NexIsPosTrackUploadAvailableCache(mNexIsPosTrackUploadAvailableCache,
                                                             false);
        ksys::gdt::setFlag_NexIsSaveDataUploadAvailableCache(mNexIsSaveDataUploadAvailableCache,
                                                             false);
        ksys::gdt::setFlag_NexPosTrackUploadIntervalHoursCache(mNexPosTrackUploadIntervalHoursCache,
                                                               false);
        ksys::gdt::setFlag_NexsSaveDataUploadIntervalHoursCache(
            mNexSaveDataUploadIntervalHoursCache, false);

        mgr->setS32(mCtrlModeFree, "PlayReport_CtrlMode_Free");
        mgr->setS32(mCtrlModeExt, "PlayReport_CtrlMode_Ext");
        mgr->setS32(mCtrlModeFullKey, "PlayReport_CtrlMode_FullKey");
        mgr->setS32(mCtrlModeHandheld, "PlayReport_CtrlMode_Handheld");
        mgr->setS32(mCtrlModeConsoleFree, "PlayReport_CtrlMode_Console_Free");
        mgr->setS32(mCtrlModeConsoleExt, "PlayReport_CtrlMode_Console_Ext");
        mgr->setS32(mCtrlModeConsoleFullKey, "PlayReport_CtrlMode_Console_FullKey");
        mgr->setS32(mPlayTimeHandheld, "PlayReport_PlayTime_Handheld");
        mgr->setS32(mPlayTimeConsole, "PlayReport_PlayTime_Console");
    }

    mResetSlot.release();
}

void SaveSystem::startAutoSaveTimer(f32 value) {
    if (isBusy())
        return;

    mFlags1a50 |= 0x8;
    mAutoSaveTimer = value;
}

bool SaveSystem::isBusy() {
    switch (mState) {
    case State::LoadSaveSlot:
    case State::LoadSaveSlotCaptions:
    case State::LoadSaveSlotDone:
    case State::LoadOptionSave:
    case State::WaitForOptionSaveLoad:
    case State::LoadTrackBlock:
    case State::WaitForTrackBlockLoad:
    case State::GameClearSaveBegin:
    case State::FinishGameClearSave:
    case State::LoadTrackBlockFile:
    case State::WaitForTrackBlockFileLoad:
        return true;
    default:
        return false;
    }
}

// NON_MATCHING: codegen only, equivalent expression form. The original leaves the final
// doNotFreezeScene() query as a branch returning 0 or 1; the compiler here folds the two constant
// returns into a single value zero-extending the boolean. The result is identical.
s32 SaveSystem::getPauseState() {
    if (!PauseCtrl::instance())
        return 0;

    s32 state = 0;
    if (PauseCtrl::instance()->testFlag(6))
        state = 2;
    else if (PauseCtrl::instance()->doNotFreezeScene())
        state = 1;
    return state;
}

const sead::SafeString& SaveSystem::getSaveMapName() {
    const sead::SafeString& map_type = StageInfo::getCurrentMapType();
    if (map_type.isEqual(sTitleMenu))
        return sDefaultMapName;
    if (gameSceneStartedBgProcessingAndNotFinished())
        return sDefaultMapName;
    if (mStr1e68.isEmpty())
        return map_type;
    return mStr1e68;
}

bool SaveSystem::tryAutoSave(bool request, bool check_event) {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return false;

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return false;

    if (save_mgr->mMode != 0)
        return false;
    if (mState != State::Idle)
        return false;

    if (StageInfo::getCurrentMapType().isEqual(sTitleMenu))
        return false;

    if (!ksys::gdt::getFlag_AutoSaveOnOff(false))
        return false;

    if (mFlags1a50 & 0x4)
        return false;

    if (!ksys::gdt::getFlag_IsPlayed_Demo102_0(false) || ksys::gdt::isSaveProhibited() ||
        mIsSaveBlocked || (mFlags1a50 & 0x1008) != 0 || ui::isSelectedRuneEqualToItemType(3) ||
        ui::return0() || StageInfo::getCurrentMapType().isEmpty()) {
        if (!ksys::gdt::getFlag_IsPlayed_Demo102_0(false) || (mFlags1a50 & 0x1008) == 0x8) {
            mIsAutoSavePending = true;
            mIsSaveDisabled = true;
        }
        return false;
    }

    s32 current_hart = 0;
    gdt_mgr->getParam().get().getS32(&current_hart, "CurrentHart");
    if (current_hart == 0)
        return false;
    gdt_mgr->getParam().get1().getS32(&current_hart, "CurrentHart");
    if (current_hart == 0)
        return false;

    if (check_event) {
        if (ksys::evt::Manager::instance() &&
            (ksys::evt::Manager::instance()->hasActiveEvent() ||
             ksys::evt::Manager::instance()->mNoActiveEventFrameCount <= 0x13)) {
            if (!request)
                return false;
            mIsAutoSavePending = true;
            return false;
        }
    }

    mState = State::AutoSaveCountdown;
    mAutoSaveCountdown = 0x10;
    return true;
}

void SaveSystem::stateWriteCaptionJpeg() {
    State next_state;
    if (ui::getSaveState() == 7 || ui::getSaveState() == 0) {
        sead::FormatFixedSafeString<32> path("%d/caption.jpg", mSaveSlotNumber);
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            const u8* buffer = ui::getCaptureJpegBuffer();
            const s32 size = ui::getCaptureJpegSize();
            if ((mFlags1a50 & 0x180) == 0) {
                const s32 idx = static_cast<u32>(mSaveSlotNumber) < 8 ? mSaveSlotNumber : 0;
                mSaveSlotInfo[idx].mInfoNumber = size;
            }
            if ((mFlags1a50 & 0x180) == 0)
                save_mgr->saveJpegToFile(path, buffer, size, 0x2800);
        }
        next_state = State::WriteCaptionJpegDone;
    } else {
        if (ui::getSaveState() != -1)
            return;
        if (auto* gdt_mgr = ksys::gdt::Manager::instance())
            gdt_mgr->mBitFlags.reset(ksys::gdt::Manager::BitFlag::SavingSaveData);
        next_state = State::Idle;
    }
    mState = next_state;
}

// NON_MATCHING: codegen only. The original fetches the singleton pointers separately in every
// switch arm; the compiler here hoists some of those loads, folds the signed countdown comparison
// into the equivalent decrement-and-test form and places the cold branches differently. The logic
// and every call are the same.
void SaveSystem::calc() {
    if (mFlags1a50 & 0x800)
        return;

    if (!ksys::gdt::SaveMgr::instance())
        return;

    if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
        s32 value = 0;
        if (gdt_mgr->getParam().get().getBuffer()->getS32IfCopied(&value, "CurrentRupee", false,
                                                                  true)) {
            gdt_mgr->setBool(true, "IsGet_Rupee");
        }
    }

    switch (mState) {
    case State::StartWriteSaveSlot:
        stateStartWriteSaveSlot();
        break;
    case State::WriteCaptionJpeg:
        stateWriteCaptionJpeg();
        break;
    case State::WriteCaptionJpegDone:
        mState = State::Idle;
        break;
    case State::LoadSaveSlotCaptions:
        stateLoadSaveSlotCaptions();
        break;
    case State::AutoSaveCountdown:
        if (mAutoSaveCountdown < 1) {
            mState = State::AutoSaveRequest;
            return;
        }
        --mAutoSaveCountdown;
        break;
    case State::AutoSaveRequest:
        stateStartAutoSave();
        break;
    case State::AutoSaveStart:
        initA();
        break;
    case State::AutoSaveFinish:
        initC();
        break;
    case State::StartSave:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0) {
                initE(mSaveRetryCount);
                mState = State::StartSaveRetry;
                return;
            }
        }
        break;
    case State::StartSaveRetry:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0) {
                ++mSaveRetryCount;
                mState = mSaveRetryCount == 8 ? State::Idle : State::StartSave;
                if (mState != State::Idle)
                    return;
            }
        }
        break;
    case State::SavePictureBookImage:
        if (mHandle.hasParsedResource()) {
            if (mHandle.isSuccess()) {
                if (mHandle.isReadyOrNeedsParse())
                    mHandle.parseResource(nullptr);
                if (savePictureBookImage())
                    break;
            }
            mState = State::Idle;
            mHandle.requestUnload();
        }
        break;
    case State::WaitForPictureBookImageSave:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0) {
                mState = State::Idle;
                mHandle.requestUnload();
            }
        }
        break;
    case State::LoadOptionSave:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0) {
                save_mgr->__auto1(false, "option.sav");
                mState = State::WaitForOptionSaveLoad;
                return;
            }
        }
        break;
    case State::WaitForOptionSaveLoad:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0 && ksys::gdt::Manager::instance()) {
                const s32 slot = mSaveSlotNumber;
                clearAllCbsAndResetFlagsToInitial(true);
                mState = State::Idle;
                mSaveSlotNumber = slot;
                mFlags38 |= 0x20;
                loadOptions(false);
            }
        }
        break;
    case State::LoadOptionSaveDone:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0) {
                save_mgr->__auto2(false, "option.sav");
                mState = State::LoadOptionSaveFinish;
                return;
            }
        }
        break;
    case State::LoadOptionSaveFinish:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0)
                mState = State::Idle;
        }
        break;
    case State::LoadTrackBlock:
        init1A();
        break;
    case State::WaitForTrackBlockLoad:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0 && ksys::gdt::Manager::instance()) {
                if (save_mgr->mNumTrackBlocks != 0 ||
                    (ksys::PlayReportMgr::instance() &&
                     ksys::PlayReportMgr::instance()->getPlayerTrackReporter())) {
                    ksys::PlayReportMgr::instance()->getPlayerTrackReporter()->mState = 1;
                }
                const s32 slot = mSaveSlotNumber;
                clearAllCbsAndResetFlagsToInitial(true);
                mState = State::Idle;
                mSaveSlotNumber = slot;
            }
        }
        break;
    case State::SaveTrackBlock:
        init1C();
        break;
    case State::SaveTrackBlockNext:
        init1D();
        break;
    case State::GameClearSaveStart:
        init1E();
        break;
    case State::GameClearSaveBegin:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0) {
                save_mgr->enableGdtMgrChangeOnlyMode(mSaveSlotNumber);
                mState = State::FinishGameClearSave;
                return;
            }
        }
        break;
    case State::FinishGameClearSave:
        stateFinishGameClearSave();
        break;
    case State::CalculateTrackBlockSaveNumberFlagHash:
        calculateTrackBlockSaveNumberFlagHash();
        break;
    case State::SaveTrackBlockDone:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0) {
                mFlags1a50 &= ~0x4000;
                mState = State::Idle;
            }
        }
        break;
    case State::ResetGameData:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (ksys::gdt::Manager::instance()) {
                save_mgr->__auto4();
                save_mgr->__auto5();
                mState = State::WaitForGameDataReset;
                return;
            }
        }
        break;
    case State::WaitForGameDataReset:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (ksys::gdt::Manager::instance()) {
                save_mgr->__auto5();
                if (save_mgr->someCheck())
                    mState = State::Idle;
            }
        }
        break;
    case State::GameClearSaveDone:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (ksys::gdt::Manager::instance()) {
                save_mgr->__auto4();
                save_mgr->__auto5();
                mState = State::CalculateTrackBlockSaveNumberFlagHash;
                return;
            }
        }
        break;
    case State::GameClearSave:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
                if (gdt_mgr->mBitFlags.isOff(ksys::gdt::Manager::BitFlag::RequestSave)) {
                    save_mgr->__auto6(mSaveSlotNumber);
                    mState = State::SaveTrackBlockDone;
                    return;
                }
            }
        }
        break;
    case State::LoadTrackBlockFile:
        stateLoadTrackBlockFile();
        break;
    case State::WaitForTrackBlockFileLoad:
        if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
            if (save_mgr->mMode == 0 && ksys::gdt::Manager::instance()) {
                if (save_mgr->mNumTrackBlocks != 0 ||
                    (ksys::PlayReportMgr::instance() &&
                     ksys::PlayReportMgr::instance()->getPlayerTrackReporter())) {
                    ksys::PlayReportMgr::instance()->getPlayerTrackReporter()->mState = 1;
                }
                mState = State::Idle;
            }
        }
        break;
    default:
        break;
    }

    if (mState != State::Idle)
        return;

    if (mIsAutoSavePending) {
        if ((!ksys::evt::Manager::instance() ||
             (!ksys::evt::Manager::instance()->hasActiveEvent() &&
              ksys::evt::Manager::instance()->mNoActiveEventFrameCount >= 0x14)) &&
            ksys::gdt::getFlag_IsPlayed_Demo102_0(false) && !ksys::gdt::isSaveProhibited() &&
            !mIsSaveBlocked && (mFlags1a50 & 0x1008) == 0 &&
            !StageInfo::getCurrentMapType().isEmpty()) {
            if (auto* pause = PauseCtrl::instance()) {
                if (!pause->doNotFreezeScene() && !(mFlags1a50 & 0x8))
                    tryAutoSave(true, true);
            }
        }
    }

    if (!(PauseCtrl::instance() && PauseCtrl::instance()->doNotFreezeScene()) &&
        !ksys::evt::Manager::instance()->hasActiveEvent() && !gameSceneHasStageBinder() &&
        !isStageSelectState() && !StageInfo::getCurrentMapType().isEmpty()) {
        if ((mFlags1a50 & 0x4) && mPlayTime > 0.0f)
            ksys::Timer::update(&mPlayTime, -1.0f);
        if (mPlayTime <= 0.0f)
            mFlags1a50 &= ~0x4;

        if (mFlags1a50 & 0x8) {
            if (mAutoSaveTimer > 0.0f)
                ksys::Timer::update(&mAutoSaveTimer, -1.0f);
            if (mAutoSaveTimer <= 0.0f)
                mFlags1a50 &= ~0x8;
        }
    }

    if (mAutoSaveIntervalTimer > 0.0f)
        ksys::Timer::update(&mAutoSaveIntervalTimer, -1.0f);
}

void SaveSystem::init() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (save_mgr) {
        save_mgr->mBeforeSaveSignal.connect(mUpdateSaveSlotInfoSlot);
        save_mgr->mAfterSaveSignal.connect(mCallbackSlot);
        save_mgr->mAfterLoadSignal.connect(mFinishLoadSlot);

        mDelegate1c98.bind(this, &SaveSystem::tryAutoSave);
        save_mgr->mRequestAutoSaveDelegate = &mDelegate1c98;
        mDelegate1cb8.bind(this, &SaveSystem::startAutoSaveTimer);
        save_mgr->mStartAutoSaveTimerDelegate = &mDelegate1cb8;
        save_mgr->mCaptionPictSizeFlagHash =
            sead::HashCRC32::calcStringHash(ksys::gdt::flagname::CaptionPictSize());
        mDelegate1e48.bind(this, &SaveSystem::isBusy);
        save_mgr->mIsBusyDelegate = &mDelegate1e48;
    }

    if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
        mDelegate1c78.bind(this, &SaveSystem::getPauseState);
        mDelegate1cd8.bind(this, &SaveSystem::getSaveMapName);
        gdt_mgr->setCurrentRupeeFlagName(ksys::gdt::flagname::CurrentRupee());
        gdt_mgr->mDelegate1 = &mDelegate1c78;
        gdt_mgr->mGetMapNameDelegate = &mDelegate1cd8;
    }

    mFlags38 = 0;
    mFlags1a50 = 0;
    mPlayTimeSeconds = ksys::VFR::instance()->getFrameRate() * 30;
    ksys::gdt::initCommonFlags();

    if (auto* world_mgr = ksys::world::Manager::instance()) {
        if (auto* time_mgr = world_mgr->getTimeMgr())
            time_mgr->getNewDaySignal().connect(mNewDaySlot);
    }

    mGanonBeastNumFlag = ksys::gdt::FlagHandle(0);
    mGanonBeastNumS32Flag = ksys::gdt::FlagHandle(0);
    mIsAutoSavePending = false;
    mIsSaveBlocked = false;
    mState = State::ResetGameData;
}

// NON_MATCHING: codegen only, register allocation. The same release/unregister sequence and the
// same destructor calls are emitted, but the compiler allocates temporaries differently and lays
// out the shared per-slot teardown blocks slightly differently.
SaveSystem::~SaveSystem() {
    if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
        mUpdateSaveSlotInfoSlot.release();
        mCallbackSlot.release();
        mFinishLoadSlot.release();
    }

    if (auto* world_mgr = ksys::world::Manager::instance()) {
        if (world_mgr->getTimeMgr())
            mNewDaySlot.release();
    }
}

}  // namespace uking
