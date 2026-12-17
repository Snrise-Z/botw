#include "Game/Save/SaveSystem.h"

#include <codec/seadHashCRC32.h>
#include <cstring>
#include <math/seadVector.h>

#include "Game/AOC/aocHardModeManager.h"
#include "Game/E3Mgr.h"
#include "Game/PauseCtrl.h"
#include "Game/Scene/gameStageInfo.h"
#include "Game/UI/AlbumPictureIndexTable.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/GameData/gdtCommonFlags.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSaveMgr.h"
#include "KingSystem/GameData/gdtSpecialFlagNames.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/GameData/gdtTriggerParam.h"
#include "KingSystem/System/PlayReportMgr.h"
#include "KingSystem/System/ProductReporter.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ui {
void resetSaveState();
s32 getSaveState();
const u8* getCaptureJpegBuffer();
s32 getCaptureJpegSize();
void requestGraphicsCaptureOnce();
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

// Save files loaded while the E3 demo is running.
static sead::FixedSafeString<64> sE3DemoSaveFile("Save/1stPlayable");
static sead::FixedSafeString<64> sE3DemoSaveFileThl("Save/THLPresen");

// Returned by getSlotInfoByRecency when there is no save slot with the requested recency.
static SaveSystem::SaveSlotInfo sInvalidSaveSlotInfo;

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
                save_mgr->__auto1(0, "option.sav");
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

// The caption JPEG has been captured: write it to the save slot's caption file.
void SaveSystem::initC() {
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
        mState = State::AutoSaveDone;
    } else if (ui::getSaveState() == -1) {
        ksys::ui::showLoadSaveIcon_0(false);
        mState = State::Idle;
        if (auto* gdt_mgr = ksys::gdt::Manager::instance())
            gdt_mgr->mBitFlags.reset(ksys::gdt::Manager::BitFlag::SavingSaveData);
    }
}

void SaveSystem::stateStartWriteSaveSlot() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return;

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return;
    if (gdt_mgr->mBitFlags.isOn(ksys::gdt::Manager::BitFlag::RequestSave))
        return;

    if (ui::getSaveState() == 7 || ui::getSaveState() == 0) {
        if ((mFlags1a50 & 0x180) == 0) {
            mSaveSlotInfo[static_cast<u32>(mSaveSlotNumber) < 8 ? mSaveSlotNumber : 0].mInfoNumber =
                ui::getCaptureJpegSize();
            save_mgr->setCaptionPictSize(ui::getCaptureJpegSize());
        }
    } else if (ui::getSaveState() != -1) {
        return;
    }

    if (!(mFlags1a50 & 0x80)) {
        if (mFlags1a50 & 0x100)
            save_mgr->__auto6(0);
        else
            save_mgr->beginSaveSlotWrite(mSaveSlotNumber);
    }
    mState = State::WriteSaveSlot;
}

// NON_MATCHING: register allocation and instruction scheduling differ - the original materialises
// the "has hart" flags as booleans and wraps the last saved block index with a conditional
// subtraction instead of a conditional add; the same calls, flags and values are produced.
// The auto save countdown has elapsed: pick the slot to write to and start the save sequence.
void SaveSystem::stateStartAutoSave() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return;

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return;

    bool can_auto_save = ksys::gdt::getFlag_AutoSaveOnOff(false);
    if (!ksys::gdt::getFlag_IsPlayed_Demo102_0(false) || ksys::gdt::isSaveProhibited() ||
        mIsSaveBlocked || (mFlags1a50 & 0x1008) != 0 || ui::isSelectedRuneEqualToItemType(3) ||
        ui::return0() || StageInfo::getCurrentMapType().isEmpty())
        can_auto_save = false;

    s32 current_hart = 0;
    gdt_mgr->getParam().get().getS32(&current_hart, "CurrentHart");
    const bool has_hart = current_hart != 0;
    gdt_mgr->getParam().get1().getS32(&current_hart, "CurrentHart");
    const bool has_hearts = current_hart != 0;

    if (ksys::evt::Manager::instance() &&
        (ksys::evt::Manager::instance()->hasActiveEvent() ||
         ksys::evt::Manager::instance()->mNoActiveEventFrameCount <= 0x13)) {
        mIsAutoSavePending = true;
    } else if (can_auto_save && has_hart && has_hearts) {
        s32 block_number = 0;
        if (ksys::PlayReportMgr::instance() &&
            ksys::PlayReportMgr::instance()->getPlayerTrackReporter()) {
            auto* reporter = ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
            reporter->mState = 2;
            if (reporter->mLength >= 1) {
                s32 index = reporter->mStart + reporter->mLength - 1;
                if (index >= reporter->mCapacity)
                    index -= reporter->mCapacity;
                block_number = reporter->mBuffer[index].mSeq;
            }
        }

        const bool hard_mode =
            aoc::HardModeManager::instance() &&
            aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode);
        if (hard_mode)
            ksys::gdt::setFlag_TrackBlockFileNumber_Hard(block_number, false);
        else
            ksys::gdt::setFlag_TrackBlockFileNumber(block_number, false);

        const s32 slot = selectSaveSlotToWrite(true, true);
        mFlags1a50 |= 0x200;

        // The album object is laid out exactly like ui::AlbumPictureIndexTable, which is the class
        // that owns the save slot <-> album picture bookkeeping (see the member declaration).
        auto& album_picture_index_table = reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo);

        if (mSaveSlotNumber != 8 && slot != mSaveSlotNumber) {
            const s32 old_slot = static_cast<u32>(mSaveSlotNumber) < 8 ? mSaveSlotNumber : 0;
            const s32 new_slot = static_cast<u32>(slot) < 8 ? slot : 0;
            memcpy(mSaveSlotInfo[new_slot].mPictureIndices, mSaveSlotInfo[old_slot].mPictureIndices,
                   0xc0);
            album_picture_index_table.copyToSaveSlotInfo(&mSaveSlotInfo[old_slot], false);
        }

        const s32 slot_idx = static_cast<u32>(slot) < 8 ? slot : 0;
        album_picture_index_table.copyFromSaveSlotInfo(&mSaveSlotInfo[slot_idx], false);
        mAutoSaveSlotNumber = slot;
        mSaveSlotNumber = slot;
        mIsAutoSavePending = false;
        mFlags1a50 |= 0x2;
        mFlags38 &= 0xfd;
        ksys::ui::showLoadSaveIcon_0(true);

        const char* flag_name =
            (aoc::HardModeManager::instance() && aoc::HardModeManager::instance()->checkFlag(
                                                     aoc::HardModeManager::Flag::EnableHardMode)) ?
                ksys::gdt::flagname::TrackBlockFileNumber_Hard() :
                ksys::gdt::flagname::TrackBlockFileNumber();
        const u32 flag_hash = sead::HashCRC32::calcStringHash(flag_name);
        gdt_mgr->mBitFlags.set(ksys::gdt::Manager::BitFlag::RequestSave);
        gdt_mgr->mTrackerBlockSaveNumberFlagName.format("%s", "caption.sav");
        gdt_mgr->mTrackerBlockSaveNumberFlagCrc32 = flag_hash;
        mState = State::AutoSaveStart;
        ui::requestGraphicsCaptureOnce();
        return;
    }

    mState = State::Idle;
    mFlags1a50 &= 0xf87f;
    save_mgr->__auto3();
}

// The auto save data has been captured: write it to the save slot.
void SaveSystem::initA() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return;

    if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
        if (gdt_mgr->mBitFlags.isOn(ksys::gdt::Manager::BitFlag::RequestSave))
            return;
    }

    if (ui::getSaveState() == 7 || ui::getSaveState() == 0) {
        const s32 size = ui::getCaptureJpegSize();
        const s32 idx = static_cast<u32>(mSaveSlotNumber) < 8 ? mSaveSlotNumber : 0;
        mSaveSlotInfo[idx].mInfoNumber = size;
        save_mgr->setCaptionPictSize(size);
    } else if (ui::getSaveState() != -1) {
        return;
    }

    save_mgr->beginSaveSlotWrite(mSaveSlotNumber);
    mState = State::AutoSaveWrite;
}

// Loads the track block file that the caption currently refers to into the track block buffer.
void SaveSystem::init1A() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr || save_mgr->mMode != 0)
        return;

    const s32 file_number = mTrackBlockFileNumber;
    sead::FormatFixedSafeString<32> path("tracker/trackblock%02d.sav", file_number);
    if (aoc::HardModeManager::instance() &&
        aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode))
        path.format("tracker/trackblock_hard%02d.sav", file_number);

    if (!save_mgr->fileExistsOnSaveDevice(path)) {
        if (ksys::PlayReportMgr::instance() &&
            ksys::PlayReportMgr::instance()->getPlayerTrackReporter()) {
            auto* reporter = ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
            reporter->mStart = reporter->mCapacity - 1;
            reporter->mLength = 1;
            auto* block = &reporter->mBuffer[reporter->mStart];
            block->mSeq = 0;
            block->mBlockNumber = 0;
            block->mPosCount = 0;
            block->mRecordIndex = 0;
            block->mFlags = 1;
            reporter->mState = 1;
        }

        const s32 slot = mSaveSlotNumber;
        clearAllCbsAndResetFlagsToInitial(true);
        mState = State::Idle;
        mSaveSlotNumber = slot;
        return;
    }

    if (ksys::PlayReportMgr::instance()) {
        if (!ksys::PlayReportMgr::instance()->getPlayerTrackReporter()) {
            const s32 slot = mSaveSlotNumber;
            clearAllCbsAndResetFlagsToInitial(true);
            mState = State::Idle;
            mSaveSlotNumber = slot;
            return;
        }

        auto* reporter = ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
        reporter->mStart = 0;
        reporter->mLength = 0;
        ksys::PlayerTrackReporter::Block* block = reporter->mBuffer;
        if (reporter->mCapacity >= 1) {
            reporter->mStart = reporter->mCapacity - 1;
            reporter->mLength = 1;
            block = &reporter->mBuffer[reporter->mStart];
        } else {
            block = nullptr;
        }

        save_mgr->loadTrackBlockFile(path, reinterpret_cast<u8*>(block), 0xe480);
        mState = State::WaitForTrackBlockLoad;
        return;
    }

    const s32 slot = mSaveSlotNumber;
    clearAllCbsAndResetFlagsToInitial(true);
    mState = State::Idle;
    mSaveSlotNumber = slot;
}

// Starts loading the track block file that the caption refers to.
void SaveSystem::stateLoadTrackBlockFile() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr || save_mgr->mMode != 0)
        return;

    sead::FormatFixedSafeString<32> path("tracker/trackblock%02d.sav", mTrackBlockFileNumberToLoad);
    if (aoc::HardModeManager::instance() &&
        aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode))
        path.format("tracker/trackblock_hard%02d.sav", mTrackBlockFileNumberToLoad);

    if (!save_mgr->fileExistsOnSaveDevice(path) ||
        !(ksys::PlayReportMgr::instance() &&
          ksys::PlayReportMgr::instance()->getPlayerTrackReporter())) {
        const s32 slot = mSaveSlotNumber;
        clearAllCbsAndResetFlagsToInitial(true);
        mState = State::Idle;
        mSaveSlotNumber = slot;
        return;
    }

    save_mgr->loadTrackBlockFile(path, mTrackBlockBuffer, 0xe480);
    mState = State::WaitForTrackBlockFileLoad;
}

// NON_MATCHING: only instruction scheduling differs - the unrolled ring-advance loop decrements its
// counter one instruction earlier than the original; the same wrap is computed with the same trip
// count and the same calls are made.
// Saves the track block that the player track reporter currently holds.
void SaveSystem::init1C() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr || save_mgr->mMode != 0)
        return;

    if (!(mFlags1a50 & 0x180)) {
        if (ksys::PlayReportMgr::instance() &&
            ksys::PlayReportMgr::instance()->getPlayerTrackReporter()) {
            mTrackBlockSaveIndex = 0;

            auto* reporter = ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
            reporter->mState = 2;
            if (reporter->mLength >= 1) {
                const u8 file_number = reporter->getBlockByIndex(mTrackBlockSaveIndex)->mSeq;

                sead::FormatFixedSafeString<32> path("tracker/trackblock%02d.sav", file_number);
                if (aoc::HardModeManager::instance() &&
                    aoc::HardModeManager::instance()->checkFlag(
                        aoc::HardModeManager::Flag::EnableHardMode))
                    path.format("tracker/trackblock_hard%02d.sav", file_number);

                save_mgr->saveTrackBlockFile(
                    path,
                    reinterpret_cast<const u8*>(reporter->getBlockByIndex(mTrackBlockSaveIndex)),
                    0xe480, 0x10000);
                mState = State::SaveTrackBlockNext;
                return;
            }

            reporter = ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
            if (reporter->mLength > 1) {
                for (s32 i = reporter->mLength - 1; i > 0; --i) {
                    if (++reporter->mStart >= reporter->mCapacity)
                        reporter->mStart = 0;
                }
                reporter->mLength = 1;
            }
            reporter->mState = 1;
        }
    }

    mState = mIsAutoSave ? State::AutoSaveFinish : State::WriteCaptionJpeg;
}

// NON_MATCHING: only register allocation and instruction scheduling differ - a different register
// holds the temporary ring index and the unrolled ring-advance loop decrements its counter one
// instruction earlier; the same calls and values are produced.
// Saves the next track block of the player track reporter, if there is one.
void SaveSystem::init1D() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr || save_mgr->mMode != 0)
        return;

    if (ksys::PlayReportMgr::instance() &&
        ksys::PlayReportMgr::instance()->getPlayerTrackReporter()) {
        auto* reporter = ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
        reporter->mState = 2;
        ++mTrackBlockSaveIndex;
        if (reporter->mLength > mTrackBlockSaveIndex) {
            const u8 file_number = reporter->getBlockByIndex(mTrackBlockSaveIndex)->mSeq;

            sead::FormatFixedSafeString<32> path("tracker/trackblock%02d.sav", file_number);
            if (aoc::HardModeManager::instance() && aoc::HardModeManager::instance()->checkFlag(
                                                        aoc::HardModeManager::Flag::EnableHardMode))
                path.format("tracker/trackblock_hard%02d.sav", file_number);

            save_mgr->saveTrackBlockFile(
                path, reinterpret_cast<const u8*>(reporter->getBlockByIndex(mTrackBlockSaveIndex)),
                0xe480, 0x10000);
            mState = State::SaveTrackBlockNext;
            return;
        }

        reporter = ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
        if (reporter->mLength > 1) {
            for (s32 i = reporter->mLength - 1; i > 0; --i) {
                if (++reporter->mStart >= reporter->mCapacity)
                    reporter->mStart = 0;
            }
            reporter->mLength = 1;
        }
        reporter->mState = 1;
    }

    mState = mIsAutoSave ? State::AutoSaveFinish : State::WriteCaptionJpeg;
}

// NON_MATCHING: only register allocation and stack slot assignment differ - the singleton lookups
// are cached in different registers and the temporaries are laid out differently; the same state
// machine, calls and field values are produced.
// Loads the caption (save slot info) of every save slot, then the option save.
void SaveSystem::stateLoadSaveSlotCaptions() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!save_mgr || !gdt_mgr)
        return;

    mFlags38 &= 0xe3;

    bool waiting_for_load = false;
    for (;;) {
        switch (mState) {
        case State::Idle:
            return;
        case State::LoadOptionSave:
            if (auto* mgr = ksys::gdt::SaveMgr::instance()) {
                if (mgr->mMode == 0) {
                    mgr->__auto1(0, "option.sav");
                    mState = State::WaitForOptionSaveLoad;
                }
            }
            break;
        case State::WaitForOptionSaveLoad:
            if (ksys::gdt::SaveMgr::instance() && ksys::gdt::SaveMgr::instance()->mMode == 0 &&
                ksys::gdt::Manager::instance()) {
                const s32 slot = mSaveSlotNumber;
                clearAllCbsAndResetFlagsToInitial(true);
                mState = State::Idle;
                mSaveSlotNumber = slot;
                mFlags38 |= 0x20;
                loadOptions(false);
            }
            break;
        case State::LoadTrackBlock:
            init1A();
            break;
        case State::WaitForTrackBlockLoad:
            if (ksys::gdt::SaveMgr::instance() && ksys::gdt::SaveMgr::instance()->mMode == 0 &&
                ksys::gdt::Manager::instance()) {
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
            break;
        default:  // LoadSaveSlotCaptions and any transient state
            if (!waiting_for_load) {
                if (save_mgr->mMode == 0) {
                    save_mgr->__auto1(mSaveRetryCount, "caption.sav");
                    waiting_for_load = true;
                }
                break;
            }
            if (save_mgr->mMode != 0) {
                waiting_for_load = true;
                break;
            }

            mState = State::LoadSaveSlotCaptions;
            if (save_mgr->mLoadAttempts == 0) {
                const s32 idx = static_cast<u32>(mSaveRetryCount) < 8 ? mSaveRetryCount : 0;
                mSaveSlotInfo[idx].mDateTime = sead::DateTime(
                    (static_cast<u64>(ksys::gdt::getFlag_LastSaveTime_Upper(false)) << 32) |
                    static_cast<u32>(ksys::gdt::getFlag_LastSaveTime_Lower(false)));
                mShouldUpdateAlbumInfo = true;
                loadAlbumPictureIndicesForSlot(mSaveRetryCount);
                mSaveSlotInfo[idx].mIsValid = true;
                mSaveSlotInfo[idx].mSlotNumber = mSaveRetryCount;
                mSaveSlotInfo[idx].mIsAutoSave = ksys::gdt::getFlag_IsSaveByAuto(false);
                mSaveSlotInfo[idx].mIsAmiiboItem = ksys::gdt::getFlag_IsGet_Obj_AmiiboItem(false);
                mSaveSlotInfo[idx].mIsGameClear = ksys::gdt::getFlag_GameClear(false);
                mSaveSlotInfo[idx].mIsHardMode = ksys::gdt::getFlag_AoC_HardMode_Enabled(false);

                const char* location_name = nullptr;
                ksys::gdt::getFlag_SaveLocationName(&location_name, false);
                if (location_name)
                    mSaveSlotInfo[idx].mStr0c0 = location_name;

                const char* district_name = nullptr;
                ksys::gdt::getFlag_SaveDistrictName(&district_name, false);
                if (district_name)
                    mSaveSlotInfo[idx].mStr1d8 = district_name;

                mSaveSlotInfo[idx].mInfoNumber = ksys::gdt::getFlag_CaptionPictSize(false);
                if (mSaveSlotInfo[idx].mIsValid)
                    mFlags38 |= (mSaveSlotInfo[idx].mIsHardMode ? 0x10 : 0x8) | 0x4;
            } else {
                const s32 idx = static_cast<u32>(mSaveRetryCount) < 8 ? mSaveRetryCount : 0;
                mSaveSlotInfo[idx].mIsValid = false;
            }

            ++mSaveRetryCount;
            if (mSaveRetryCount != 8) {
                waiting_for_load = false;
                break;
            }

            mState = State::Idle;
            mSaveSlotNumber = 8;
            if (mFlags38 & 0x20)
                clearAllCbsAndResetFlagsToInitial(true);
            mFlags38 |= 0x3;

            for (s32 i = 0; i < 8; ++i) {
                if ((mFlags38 & 0x1) && mSaveSlotInfo[i].mIsValid) {
                    sead::CalendarTime calendar_time;
                    mSaveSlotInfo[i].mDateTime.getCalendarTime(&calendar_time);
                }
            }

            mFlags1a50 &= 0xfffd;
            selectLatestSaveSlot();
            if (!(E3Mgr::instance() && E3Mgr::instance()->isDemoMode())) {
                if ((mFlags38 & 0x4) && mSaveSlotNumber == 8)
                    mSaveSlotNumber = 0;
            }

            waiting_for_load = false;
            if (mFlags38 & 0x20)
                break;
            if (!save_mgr || !gdt_mgr)
                break;

            save_mgr->mLoadFileType = 2;
            mSaveRetryCount = 0;
            mState = State::LoadOptionSave;
            break;
        }
    }
}

// The album info has been applied to the game data: write the game clear save and drop the album
// info object that was used for it.
void SaveSystem::stateFinishGameClearSave() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return;

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return;

    if (save_mgr->mMode != 0)
        return;

    if (gdt_mgr->mBitFlags.isOn(ksys::gdt::Manager::BitFlag::LoadingSaveData))
        return;

    if (mGameClearAlbumInfo)
        mGameClearAlbumInfo->applyToGameData();

    if (mFlags1a50 & 0x4000) {
        ksys::gdt::setFlag_IsSaveByAuto(true, false);
    } else {
        gdt_mgr->setBool(true, mGanonBeastNumFlag);
        gdt_mgr->setS32(1, mGanonBeastNumS32Flag);
    }

    mFlags1a50 |= 0x200;

    if (mGameClearAlbumInfoHeap) {
        mGameClearAlbumInfoHeap->destroy();
        mGameClearAlbumInfo = nullptr;
        mGameClearAlbumInfoHeap = nullptr;
    }

    mState = State::GameClearSaveDone;
}

// Picks the flag whose hash identifies the track block file that the game clear save refers to
// and asks for the save to be written.
void SaveSystem::calculateTrackBlockSaveNumberFlagHash() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return;

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return;

    save_mgr->__auto5();
    if (!save_mgr->someCheck())
        return;

    const char* flag_name =
        (aoc::HardModeManager::instance() &&
         aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode)) ?
            ksys::gdt::flagname::TrackBlockFileNumber_Hard() :
            ksys::gdt::flagname::TrackBlockFileNumber();
    const u32 flag_hash = sead::HashCRC32::calcStringHash(flag_name);

    gdt_mgr->mBitFlags.set(ksys::gdt::Manager::BitFlag::RequestSave);
    gdt_mgr->mTrackerBlockSaveNumberFlagName.format("%s", "caption.sav");
    gdt_mgr->mTrackerBlockSaveNumberFlagCrc32 = flag_hash;
    mState = State::GameClearSave;
}

bool SaveSystem::isSaveBlocked(bool check_selected_rune) {
    if (!ksys::gdt::getFlag_IsPlayed_Demo102_0(false))
        return true;
    if (ksys::gdt::isSaveProhibited())
        return true;
    if (mIsSaveBlocked)
        return true;
    if (mFlags1a50 & 0x1008)
        return true;

    if (check_selected_rune) {
        if (ui::isSelectedRuneEqualToItemType(3))
            return true;
        if (ui::return0())
            return true;
    }

    return StageInfo::getCurrentMapType().isEmpty();
}

// Reads the album picture indices of the given save slot from the game data.
// NON_MATCHING: codegen only. The save manager's conversion flag is tested with an immediate bit
// test instead of the runtime-computed mask the original builds from the flag index; that also
// swaps the two branches of the flag test, and the clamp of the compaction index is folded away
// because the index is provably in range. The same values are read, compacted, written back and
// copied into the album table.
void SaveSystem::loadAlbumPictureIndicesForSlot(s32 slot) {
    if (static_cast<u32>(slot) > 7)
        return;

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return;

    const s32 idx = static_cast<u32>(slot) < 8 ? slot : 0;
    auto& slot_info = mSaveSlotInfo[idx];

    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (save_mgr && save_mgr->checkFlag(ksys::gdt::SaveMgr::Flag::CompactAlbumPictureIndices)) {
        // Drop the entries that hold an invalid picture index and move the remaining ones to the
        // front of the array, then write the compacted array back to the game data.
        s32 count = 0;
        for (s32 i = 0; i < 0x30; ++i) {
            s32 value = -1;
            if (gdt_mgr->getParam().get().getS32(&value, "AlbumPictureIndex", i) && value > 0x14f)
                continue;
            const s32 index = static_cast<u32>(count) < 0x30 ? count : 0;
            slot_info.mPictureIndices[index] = value;
            ++count;
        }

        if (count != 0x30) {
            for (s32 i = 0; i < 0x30; ++i) {
                s32 value = -1;
                if (i < count)
                    value = slot_info.mPictureIndices[i];
                else
                    slot_info.mPictureIndices[i] = -1;
                gdt_mgr->setS32(value, "AlbumPictureIndex", i);
            }
        }
    } else {
        s32 value = 0;
        for (s32 i = 0; i < 0x30; ++i) {
            const bool ok = gdt_mgr->getParam().get().getS32(&value, "AlbumPictureIndex", i);
            slot_info.mPictureIndices[i] = ok ? value : -1;
        }
    }

    auto& album_picture_index_table = reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo);
    album_picture_index_table.mIsInitialized = false;
    if (mShouldUpdateAlbumInfo)
        album_picture_index_table.copyFromSaveSlotInfo(&slot_info, true);
}

s32 SaveSystem::getAlbumPictureIndex(s32 index) {
    return reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo).getPictureIndex(index);
}

s32 SaveSystem::getAlbumPicturePath(sead::BufferedSafeString* path, sead::BufferedSafeString* name,
                                    s32 index) {
    auto& album = reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo);
    const s32 picture_index = album.getPictureIndex(index);
    if (picture_index == -1)
        return -1;

    const s32 size = album.getPictureSizeAndDedupeIndices(picture_index);
    if (size < 1)
        return -1;

    name->format("album/pict_%03d.jpg", picture_index);

    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return -1;

    path->copy(save_mgr->getSavePath());
    return size;
}

void SaveSystem::removeAlbumPictureIndexEntry(s32 index) {
    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return;

    // Move every following entry one place towards the front until the first unused one is
    // reached; the last entry of the array (0x2f) is then unused.
    s32 value = -1;
    for (; static_cast<u32>(index) < 0x2f; ++index) {
        gdt_mgr->getParam().get1().getS32(&value, "AlbumPictureIndex", index + 1);
        gdt_mgr->setS32(value, "AlbumPictureIndex", index);
        auto& slot = slotInfo(mSaveSlotNumber);
        slot.mPictureIndices[index] = value;
        if (value == -1)
            break;
    }

    slotInfo(mSaveSlotNumber).mPictureIndices[0x2f] = -1;
    gdt_mgr->setS32(-1, "AlbumPictureIndex", 0x2f);
    reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo).mIsInitialized = false;
}

// Re-registers the reset callbacks and asks the game data manager to reset every flag to its
// initial value. When @a copy_album_table is set, the album picture indices of the current save
// slot are stored back into that slot first.
void SaveSystem::clearAllCbsAndResetFlagsToInitial(bool copy_album_table) {
    if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
        gdt_mgr->mResetSignal.connect(mResetSlot);
        gdt_mgr->mResetSignal.connect(mResetSlot2);
        gdt_mgr->requestResetAllFlagsToInitial();
        mFlags1a50 &= ~0x1;
    }

    if (copy_album_table) {
        if (mSaveSlotNumber != 8) {
            auto& album_picture_index_table =
                reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo);
            const s32 idx = static_cast<u32>(mSaveSlotNumber) < 8 ? mSaveSlotNumber : 0;
            album_picture_index_table.copyToSaveSlotInfo(&mSaveSlotInfo[idx], false);
        }
        mSaveSlotNumber = 8;
    }
}

// Picks the save slot that was written most recently and stores its number.
void SaveSystem::selectLatestSaveSlot() {
    if (!(mFlags38 & 1))
        return;

    u64 latest_time = 0;
    for (s32 i = 0; i < 8; ++i) {
        const auto& info = mSaveSlotInfo[i];
        if (!info.mIsValid)
            continue;

        const u64 time = info.mDateTime.getUnixTime();
        if (latest_time < time) {
            mSaveSlotNumber = i;
            latest_time = time;
        }
    }
}

// Returns the save slot index of the @a index-th most recently written save, or -1 when there is
// no such slot. Auto saves are demoted so that they are preferred for overwriting.
// NON_MATCHING: codegen only. Instruction selection and scheduling differ: the original folds
// the slot info offset into a single scaled add, keeps an upper bound check on the slot indices
// that this build can prove redundant, and evaluates the two date times in the opposite order.
// The same slots are collected, the same insertion sort is run and the same index is returned.
s32 SaveSystem::getSlotIndexByRecency(s32 index, bool ignore_hard_mode) {
    if (static_cast<u32>(index) > 7)
        return -1;

    if (countValidSaveSlots(ignore_hard_mode) <= index)
        return -1;

    if (!(mFlags38 & 1))
        return -1;

    // Collect the valid save slots, most recently written first.
    s32 slot_indices[8];
    for (s32 i = 0; i < 8; ++i)
        slot_indices[i] = -1;

    for (s32 i = 0; i < 8; ++i) {
        const auto& info = mSaveSlotInfo[i];
        if (!ignore_hard_mode &&
            info.mIsHardMode != (aoc::HardModeManager::instance() &&
                                 aoc::HardModeManager::instance()->checkFlag(
                                     aoc::HardModeManager::Flag::EnableHardMode)))
            continue;
        if (!info.mIsValid)
            continue;

        slot_indices[i] = i;
        for (s32 j = 0; j < i; ++j) {
            if (slot_indices[j] == -1 ||
                mSaveSlotInfo[slot_indices[j]].mDateTime.getUnixTime() <
                    mSaveSlotInfo[slot_indices[i]].mDateTime.getUnixTime()) {
                const s32 tmp = slot_indices[j];
                slot_indices[j] = slot_indices[i];
                slot_indices[i] = tmp;
            }
        }
    }

    // An auto save may be overwritten; make sure it is picked before a manual save.
    if (slot_indices[7] != -1 && !slotInfo(slot_indices[7]).mIsAutoSave) {
        const s32 tmp = slot_indices[7];
        slot_indices[7] = slot_indices[6];
        slot_indices[6] = tmp;
    }

    return static_cast<u32>(slot_indices[index]) < 8 ? slot_indices[index] : -1;
}

// Counts the save slots that hold valid data.
// NON_MATCHING: codegen only. The original materialises the boolean right-hand side of the hard
// mode comparison with a separate normalisation before combining it with the slot flag, so clang
// emits a normalise-then-exclusive-or sequence; this build compares the already-boolean slot
// flag directly. The slots are examined in the same order and the same sum is returned.
s32 SaveSystem::countValidSaveSlots(bool ignore_hard_mode) {
    if (!(mFlags38 & 1))
        return 0;

    s32 count = 0;
    if (ignore_hard_mode) {
        for (s32 i = 0; i < 8; ++i)
            count += mSaveSlotInfo[i].mIsValid;
    } else {
        for (s32 i = 0; i < 8; ++i) {
            if (mSaveSlotInfo[i].mIsHardMode != (aoc::HardModeManager::instance() &&
                                                 aoc::HardModeManager::instance()->checkFlag(
                                                     aoc::HardModeManager::Flag::EnableHardMode)))
                continue;
            count += mSaveSlotInfo[i].mIsValid;
        }
    }
    return count;
}

// The info of the save slot that holds the @a index-th most recently written save.
SaveSystem::SaveSlotInfo* SaveSystem::getSlotInfoByRecency(s32 index, bool ignore_hard_mode) {
    if (static_cast<u32>(index) > 7)
        return &sInvalidSaveSlotInfo;

    const s32 slot = getSlotIndexByRecency(index, ignore_hard_mode);
    if (slot < 0)
        return &sInvalidSaveSlotInfo;

    return &mSaveSlotInfo[static_cast<u32>(slot) < 8 ? slot : 0];
}

// Returns whether the most recently written save slot holds a hard mode save.
bool SaveSystem::isLatestSaveHardMode() {
    if (!(mFlags38 & 0x10))
        return false;

    auto* info = getSlotInfoByRecency(0, true);
    if (!info->mIsValid)
        return false;
    return info->mIsHardMode;
}

// Returns the number of the most recently written normal-mode save slot, or 8 if there is none.
s32 SaveSystem::getLatestNormalModeSaveSlot() {
    if (!(mFlags38 & 0x8))
        return 8;

    for (s32 i = 0; i < 8; ++i) {
        auto* info = getSlotInfoByRecency(i, true);
        if (!info->mIsHardMode && info->mIsValid)
            return info->mSlotNumber;
    }
    return 8;
}

bool SaveSystem::requestLoadOptionSaveMaybe() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!save_mgr || !gdt_mgr)
        return false;

    save_mgr->mLoadFileType = 2;
    mSaveRetryCount = 0;
    mState = State::LoadOptionSave;
    return true;
}

// Copies the album picture indices of the current save slot back into that slot and deselects
// the slot.
void SaveSystem::commitAlbumInfoToCurrentSlot() {
    if (mSaveSlotNumber != 8)
        reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo)
            .copyToSaveSlotInfo(&slotInfo(mSaveSlotNumber), false);
    mSaveSlotNumber = 8;
}

bool SaveSystem::invalidateAutoSaveSlots() {
    if (mState != State::Idle)
        return false;

    for (s32 i = 0; i < 8; ++i) {
        if (mSaveSlotInfo[i].mIsValid && mSaveSlotInfo[i].mIsAutoSave)
            mSaveSlotInfo[i].mIsValid = false;
    }
    return true;
}

// NON_MATCHING: codegen only. The compiler folds the slot number, save system state and save
// manager checks into a single combined branch, whereas the original emits them as separate
// guarded returns; the remaining checks and the success path are identical. All the checks are
// evaluated in the same order and the same slot is selected.
bool SaveSystem::requestSaveToSlot(s32 slot) {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (static_cast<u32>(slot) > 7 || mState != State::Idle || !save_mgr || save_mgr->mMode != 0 ||
        !ksys::gdt::getFlag_IsPlayed_Demo102_0(false) || ksys::gdt::isSaveProhibited() ||
        mIsSaveBlocked || (mFlags1a50 & 0x1008) || StageInfo::getCurrentMapType().isEmpty())
        return false;

    mFlags1a50 |= 0x4200;
    mSaveSlotNumber = slot;
    mState = State::GameClearSaveStart;
    return true;
}

void SaveSystem::requestAutoSaveForGameClear(const sead::SafeString& flag) {
    if (mState != State::Idle)
        return;

    if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
        mGanonBeastNumFlag = gdt_mgr->getBoolHandle(flag);
        mGanonBeastNumS32Flag = gdt_mgr->getS32Handle("Defeated_Enemy_GanonBeast_Num");
    }

    mState = State::GameClearSaveStart;
}

// Picks the save slot to write to.
// @param check_recency     reuse the most recently written slot when it was written just now
// @param pick_unused_slot  do not recycle an existing (valid) slot
// NON_MATCHING: codegen only. Equivalent expression form and different branch layout: the hard
// mode check of the manual slot scan compares the slot's hard mode flag with the manager's flag
// word directly instead of exclusive-oring the two normalised booleans, and because that scan
// returns the matching slot from inside the loop rather than carrying it in a local variable, the
// compiler lays out the loop exits and the cold scan that follows it (the one taken when there is
// no hard mode manager) differently. The same slots are examined in the same order, the same
// calls are made and the same slot number is returned.
s32 SaveSystem::selectSaveSlotToWrite(bool check_recency, bool pick_unused_slot) {
    // Prefer an existing manual save that was written with the current hard mode setting.
    if (!pick_unused_slot && (mFlags38 & 1)) {
        for (s32 i = 0; i < 8; ++i) {
            const auto& info = mSaveSlotInfo[i];
            if (info.mIsHardMode != (aoc::HardModeManager::instance() &&
                                     aoc::HardModeManager::instance()->checkFlag(
                                         aoc::HardModeManager::Flag::EnableHardMode)))
                continue;
            if (!info.mIsValid)
                continue;
            if (info.mIsAutoSave)
                continue;
            return i;
        }
    }

    // Reuse the most recently written slot when it was written less than a minute ago.
    if (check_recency) {
        auto* info = getSlotInfoByRecency(0, false);
        if (info->mIsValid && info->mIsAutoSave) {
            const sead::DateTime date_time(info->mDateTime);
            if (date_time.diffToNow().getSpan() < 60)
                return info->mSlotNumber;
        }
    }

    // Use an unused slot while the save file still has room for another one.
    if (mFlags38 & 1) {
        const s32 num_valid = countValidSaveSlots(false);

        s32 max_slots = 6;
        if (aoc::HardModeManager::instance() &&
            aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode))
            max_slots = 2;

        if (num_valid < max_slots) {
            for (s32 i = 0; i < 8; ++i) {
                if (!mSaveSlotInfo[i].mIsValid)
                    return i;
            }
        }
    }

    // Otherwise overwrite an existing auto save, least recently written first.
    for (s32 i = 7; i >= 0; --i) {
        auto* info = getSlotInfoByRecency(i, false);
        if (info->mIsValid && info->mIsAutoSave)
            return info->mSlotNumber;
    }

    for (s32 i = 0; i < 8; ++i) {
        if ((mFlags38 & 1) && mSaveSlotInfo[i].mIsValid) {
            sead::CalendarTime calendar_time;
            mSaveSlotInfo[i].mDateTime.getCalendarTime(&calendar_time);
        }
    }

    return 0;
}

// Writes the picture book image that mHandle holds into the save data.
bool SaveSystem::savePictureBookImage() {
    auto* res = sead::DynamicCast<sead::DirectResource>(mHandle.getResource());
    if (!res) {
        mState = State::Idle;
        mHandle.requestUnload();
        return false;
    }

    if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
        const s32 size = res->getRawSize();
        sead::FormatFixedSafeString<128> flag_name("PictureBookSize_%s", mPictureBookName.cstr());
        if (!gdt_mgr->setS32(size, flag_name))
            return false;
    }

    sead::FormatFixedSafeString<128> path("pict_book/%s.jpg", mPictureBookName.cstr());
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return false;

    mState = State::WaitForPictureBookImageSave;
    mFlags1a50 |= 0x400;
    return save_mgr->saveJpegToFile(path, res->getRawData(), res->getRawSize(), res->getRawSize());
}

bool SaveSystem::saveAlbumPicture(const u8* data, const sead::SafeString& name, s32 data_size) {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr || save_mgr->mMode != 0)
        return false;
    if (mState != State::Idle)
        return false;

    if (mSaveSlotNumber == 8)
        mSaveSlotNumber = 0;

    s32 album_slot = -1;
    auto& album = reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo);
    album.findFreeAlbumSlot(&album_slot);
    if (album_slot == -1)
        return false;

    const s32 picture_index = album.findFreePictureIndex();
    if (picture_index == -1)
        return false;

    album.findAlbumSlotByPictureIndex(&album_slot, picture_index);
    album.setPictureIndex(album_slot, picture_index);
    album.setPictureSize(picture_index, data_size);

    sead::FormatFixedSafeString<32> file_name("album/pict_%03d.jpg", picture_index);

    save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return false;

    ksys::gdt::setFlag_AlbumPictureActorName(name, picture_index, false);

    if (ksys::world::Manager::instance()->isAocField()) {
        ksys::gdt::setFlag_AlbumSaveLocationName("EnduranceDungeon", picture_index, false);
    } else {
        const char* location_name;
        ksys::gdt::getFlag_SaveLocationName(&location_name, false);
        if (location_name)
            ksys::gdt::setFlag_AlbumSaveLocationName(location_name, picture_index, false);
    }

    const char* district_name;
    ksys::gdt::getFlag_SaveDistrictName(&district_name, false);
    if (district_name)
        ksys::gdt::setFlag_AlbumSaveDistrictName(district_name, picture_index, false);

    mState = State::SaveAlbumPicture;
    mFlags1a50 |= 0x400;

    const bool saved = save_mgr->saveAlbumPicture(file_name, data, data_size, 0x10000);
    if (!saved) {
        mState = State::Idle;
        mFlags1a50 &= ~0x400;
    }
    return saved;
}

// Registers the given photo in the picture book and writes it into the save data.
// NON_MATCHING: codegen only. The compiler lays out the data size guard before the save system
// state guard, so the two independent early returns are emitted in the opposite order; every
// guard, every call and the resulting behaviour are the same.
bool SaveSystem::registerPictureBookPhoto(const u8* data, const sead::SafeString& name,
                                          s32 data_size) {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr || save_mgr->mMode != 0)
        return false;
    if (mState != State::Idle)
        return false;

    if (static_cast<u32>(data_size) >= 0x5000)
        return false;

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return false;

    if (mSaveSlotNumber == 8)
        mSaveSlotNumber = 0;

    sead::FormatFixedSafeString<128> size_flag_name("PictureBookSize_%s", name.cstr());
    gdt_mgr->setS32(data_size, size_flag_name);

    // A picture book entry is only marked as new the first time it is registered.
    sead::FormatFixedSafeString<128> registered_flag_name("IsRegisteredPictureBook_%s",
                                                          name.cstr());
    bool registered = false;
    gdt_mgr->getParam().get().getBool(&registered, registered_flag_name);
    if (!registered) {
        gdt_mgr->setBool(true, registered_flag_name);
        sead::FormatFixedSafeString<128> new_flag_name("IsNewPictureBook_%s", name.cstr());
        gdt_mgr->setBool(true, new_flag_name);
    }

    sead::FormatFixedSafeString<128> path("pict_book/%s.jpg", name.cstr());
    save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return false;

    mState = State::RegisterPictureBookPhoto;
    mFlags1a50 |= 0x400;

    const bool saved = save_mgr->saveAlbumPicture(path, data, data_size, 0x5000);
    if (!saved) {
        mState = State::Idle;
        mFlags1a50 &= ~0x400;
    }
    return saved;
}

s32 SaveSystem::getPictureBookPicturePath(sead::BufferedSafeString* path,
                                          sead::BufferedSafeString* name,
                                          const sead::SafeString& actor_name) {
    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return -1;

    s32 size = -1;
    sead::FormatFixedSafeString<128> flag_name("PictureBookSize_%s", actor_name.cstr());
    gdt_mgr->getParam().get().getS32(&size, flag_name);
    if (size < 1)
        return -1;

    name->format("pict_book/%s.jpg", actor_name.cstr());

    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return -1;

    path->copy(save_mgr->getSavePath());
    return size;
}

s32 SaveSystem::getCaptionPicturePath(sead::BufferedSafeString* path,
                                      sead::BufferedSafeString* name, s32 index) {
    if (!ksys::gdt::Manager::instance())
        return -1;

    const s32 slot_idx = getSlotIndexByRecency(index, false);
    if (slot_idx < 0)
        return -1;

    const auto& slot = slotInfo(slot_idx);
    if (!slot.mIsValid)
        return -1;
    if (slot.mInfoNumber == -1)
        return -1;

    name->format("%d/caption.jpg", slot_idx);

    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return -1;

    path->copy(save_mgr->getSavePath());
    return slot.mInfoNumber;
}

void SaveSystem::loadOptions(bool force) {
    if (mOptionsValid && !force)
        return;

    mOptionsValid = true;
    mBalloonTextOnOff = ksys::gdt::getFlag_BalloonTextOnOff(false);
    mCameraUpDownReverse = ksys::gdt::getFlag_CameraUpDownReverse(false);
    mCameraRLReverse = ksys::gdt::getFlag_CameraRLReverse(false);
    mTextRubyOnOff = ksys::gdt::getFlag_TextRubyOnOff(false);
    mJumpButtonChange = ksys::gdt::getFlag_JumpButtonChange(false);
    mStickSensitivity = ksys::gdt::getFlag_StickSensitivity(false);
    mGyroOnOff = ksys::gdt::getFlag_GyroOnOff(false);
    mMiniMapDirection = ksys::gdt::getFlag_MiniMapDirection(false);
    mAmiiboItemOnOff = ksys::gdt::getFlag_AmiiboItemOnOff(false);
    mMainScreenOnOff = ksys::gdt::getFlag_MainScreenOnOff(false);
    mTextWindowChange = ksys::gdt::getFlag_TextWindowChange(false);
    mVoiceLanguage = ksys::gdt::getFlag_VoiceLanguage(false);
    mPlayReportAllPlayTime = ksys::gdt::getFlag_PlayReport_AllPlayTime(false);
    mTrackBlockFileNumber = ksys::gdt::getFlag_TrackBlockFileNumber(false);
    mOptionLatestAoCVerPlayed = ksys::gdt::getFlag_Option_LatestAoCVerPlayed(false);
    mIsLastPlayHardMode = ksys::gdt::getFlag_IsLastPlayHardMode(false);
    mTrackBlockFileNumberHard = ksys::gdt::getFlag_TrackBlockFileNumber_Hard(false);
    mAudioChannelMono = ksys::gdt::getFlag_PlayReport_AudioChannel_Mono(false);
    mAudioChannelStereo = ksys::gdt::getFlag_PlayReport_AudioChannel_Stereo(false);
    mAudioChannel5_1ch = ksys::gdt::getFlag_PlayReport_AudioChannel_5_1ch(false);
    mAudioChannelOther = ksys::gdt::getFlag_PlayReport_AudioChannel_Other(false);
    mNexLastUploadSaveDataTime = ksys::gdt::getFlag_NexLastUploadSaveDataTime(false);
    mNexLastUploadTrackBlockTime = ksys::gdt::getFlag_NexLastUploadTrackBlockTime(false);
    mNexLastUploadTrackBlockHardIndex = ksys::gdt::getFlag_NexLastUploadTrackBlockHardIndex(false);
    mNexLastUploadTrackBlockIndex = ksys::gdt::getFlag_NexLastUploadTrackBlockIndex(false);
    mNexUniqueIDUpper = ksys::gdt::getFlag_NexUniqueID_Upper(false);
    mNexUniqueIDLower = ksys::gdt::getFlag_NexUniqueID_Lower(false);
    mNexIsPosTrackUploadAvailableCache =
        ksys::gdt::getFlag_NexIsPosTrackUploadAvailableCache(false);
    mNexIsSaveDataUploadAvailableCache =
        ksys::gdt::getFlag_NexIsSaveDataUploadAvailableCache(false);
    mNexPosTrackUploadIntervalHoursCache =
        ksys::gdt::getFlag_NexPosTrackUploadIntervalHoursCache(false);
    mNexSaveDataUploadIntervalHoursCache =
        ksys::gdt::getFlag_NexsSaveDataUploadIntervalHoursCache(false);

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return;

    // The play report counters are only updated while no option save is being loaded, so they are
    // read straight from the trigger parameter instead of the common flag helpers.
    s32 value = 0;
    if (gdt_mgr->getParam().get().getS32(&value, "PlayReport_CtrlMode_Free"))
        mCtrlModeFree = value;
    value = 0;
    if (gdt_mgr->getParam().get().getS32(&value, "PlayReport_CtrlMode_Ext"))
        mCtrlModeExt = value;
    value = 0;
    if (gdt_mgr->getParam().get().getS32(&value, "PlayReport_CtrlMode_FullKey"))
        mCtrlModeFullKey = value;
    value = 0;
    if (gdt_mgr->getParam().get().getS32(&value, "PlayReport_CtrlMode_Handheld"))
        mCtrlModeHandheld = value;
    value = 0;
    if (gdt_mgr->getParam().get().getS32(&value, "PlayReport_CtrlMode_Console_Free"))
        mCtrlModeConsoleFree = value;
    value = 0;
    if (gdt_mgr->getParam().get().getS32(&value, "PlayReport_CtrlMode_Console_Ext"))
        mCtrlModeConsoleExt = value;
    value = 0;
    if (gdt_mgr->getParam().get().getS32(&value, "PlayReport_CtrlMode_Console_FullKey"))
        mCtrlModeConsoleFullKey = value;
    value = 0;
    if (gdt_mgr->getParam().get().getS32(&value, "PlayReport_PlayTime_Handheld"))
        mPlayTimeHandheld = value;
    value = 0;
    if (gdt_mgr->getParam().get().getS32(&value, "PlayReport_PlayTime_Console"))
        mPlayTimeConsole = value;
}

bool SaveSystem::hasNoSelectedSaveSlot() {
    if (E3Mgr::instance() && E3Mgr::instance()->isDemoMode())
        return false;

    return mSaveSlotNumber == 8;
}

// Stops the player track reporter and returns the file number of its newest track block.
s32 SaveSystem::getTrackBlockFileNumberForSave() {
    s32 file_number = 0;
    if (ksys::PlayReportMgr::instance() &&
        ksys::PlayReportMgr::instance()->getPlayerTrackReporter()) {
        auto* reporter = ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
        reporter->mState = 2;
        if (reporter->mLength >= 1)
            file_number = reporter->getBlockByIndex(reporter->mLength - 1)->mSeq;
    }
    return file_number;
}

// NON_MATCHING: instruction scheduling only. The original stores the cleared mFlags38 bit before
// the slot number / state stores, and zeroes the return value one instruction later on the
// mFlags1a50 clean-up path; the same instructions are emitted in a different order.
bool SaveSystem::requestSave() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return false;

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return false;

    if (ksys::gdt::getFlag_IsPlayed_Demo102_0(false) && !ksys::gdt::isSaveProhibited() &&
        !mIsSaveBlocked && !(mFlags1a50 & 0x1008) && !StageInfo::getCurrentMapType().isEmpty()) {
        s32 hart = 0;
        gdt_mgr->getParam().get().getS32(&hart, "CurrentHart");
        if (hart == 0)
            return false;

        // Remember the track block number of the save that is about to be written.
        if (!hasNoSelectedSaveSlot()) {
            if (aoc::HardModeManager::instance() && aoc::HardModeManager::instance()->checkFlag(
                                                        aoc::HardModeManager::Flag::EnableHardMode))
                ksys::gdt::setFlag_TrackBlockFileNumber_Hard(getTrackBlockFileNumberForSave(),
                                                             false);
            else
                ksys::gdt::setFlag_TrackBlockFileNumber(getTrackBlockFileNumberForSave(), false);
        }

        const s32 slot = selectSaveSlotToWrite(false, false);
        mFlags1a50 |= 0x200;

        const char* flag_name =
            (aoc::HardModeManager::instance() && aoc::HardModeManager::instance()->checkFlag(
                                                     aoc::HardModeManager::Flag::EnableHardMode)) ?
                ksys::gdt::flagname::TrackBlockFileNumber_Hard() :
                ksys::gdt::flagname::TrackBlockFileNumber();
        const u32 flag_hash = sead::HashCRC32::calcStringHash(flag_name);
        gdt_mgr->mBitFlags.set(ksys::gdt::Manager::BitFlag::RequestSave);
        gdt_mgr->mTrackerBlockSaveNumberFlagName.format("%s", "caption.sav");
        gdt_mgr->mTrackerBlockSaveNumberFlagCrc32 = flag_hash;

        // Move the album picture indices of the old slot to the slot that is about to be written.
        if (mSaveSlotNumber != 8 && slot != mSaveSlotNumber) {
            memcpy(slotInfo(slot).mPictureIndices, slotInfo(mSaveSlotNumber).mPictureIndices, 0xc0);
            reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo)
                .copyToSaveSlotInfo(&slotInfo(mSaveSlotNumber), false);
        }

        reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo)
            .copyFromSaveSlotInfo(&slotInfo(slot), false);

        mFlags38 &= ~0x2;
        mTargetSaveSlotNumber = slot;
        mSaveSlotNumber = slot;
        mState = State::StartWriteSaveSlot;
        mFlags1a50 |= 0x2;
        mIsAutoSavePending = false;
        return true;
    }

    if (!ksys::gdt::getFlag_IsPlayed_Demo102_0(false)) {
        ksys::gdt::setFlag_IsPlayed_Demo102_0(true, false);
        return false;
    }

    if (mFlags1a50 & 0x8)
        mFlags1a50 &= ~0x8;
    return false;
}

bool SaveSystem::isIdle() {
    if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
        if (save_mgr->mMode == 0)
            return mState == State::Idle;
    }
    return false;
}

bool SaveSystem::triggerAutoSaveFromArea(ksys::act::Actor* actor) {
    if (actor) {
        if (auto* object = actor->getMapObject()) {
            auto& iter = object->getMubinIter();
            u32 hash_id = 0;
            iter.tryGetParamUIntByKey(&hash_id, "HashId");
            // Do not trigger another auto save while the interval of the same area has not passed.
            if (mLastAutoSaveAreaHash != hash_id || mAutoSaveIntervalTimer <= 0.0f)
                mLastAutoSaveAreaHash = hash_id;
            else
                return false;
        }
    }

    mAutoSaveIntervalTimer = static_cast<f32>(ksys::VFR::instance()->getFrameRate() * 60);
    return tryAutoSave(false, true);
}

bool SaveSystem::loadOptionsStart() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!save_mgr || !gdt_mgr)
        return false;

    if (save_mgr->mMode != 0)
        return false;

    if (mState != State::Idle)
        return false;

    if (!save_mgr->mIsDemo) {
        const char* flag_name =
            (aoc::HardModeManager::instance() && aoc::HardModeManager::instance()->checkFlag(
                                                     aoc::HardModeManager::Flag::EnableHardMode)) ?
                ksys::gdt::flagname::TrackBlockFileNumber_Hard() :
                ksys::gdt::flagname::TrackBlockFileNumber();
        const u32 flag_hash = sead::HashCRC32::calcStringHash(flag_name);
        gdt_mgr->mBitFlags.set(ksys::gdt::Manager::BitFlag::RequestSave);
        gdt_mgr->mTrackerBlockSaveNumberFlagName.format("%s", "option.sav");
        gdt_mgr->mTrackerBlockSaveNumberFlagCrc32 = flag_hash;
        mState = State::LoadOptionSaveDone;
    }

    loadOptions(true);
    return true;
}

bool SaveSystem::setRetryData() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr)
        return false;

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr)
        return false;

    s32 hart = 0;
    gdt_mgr->getParam().get().getS32(&hart, "CurrentHart");
    if (hart == 0)
        return false;

    const sead::Vector3f pos(-255.6169f, 130.3125f, 394.5619f);
    ksys::gdt::setFlag_Last_Ridden_Horse_Pos(pos, false);
    ksys::gdt::setFlag_PlayerSavePos(pos, false);
    gdt_mgr->allocRetryBuffer(ui::getHeap());

    mFlags38 &= ~0x2;
    mFlags1a50 |= 0x22;
    return true;
}

bool SaveSystem::startLoad2(s32 save_slot) {
    if (E3Mgr::instance() && E3Mgr::instance()->isDemoMode() &&
        !E3Mgr::instance()->isRidDemoAndDemoStartSelected()) {
        if (StageInfo::getCurrentMapType().isEqual(sTitleMenu))
            return requestLoadE3DemoSave();
    }

    if ((mFlags1a50 & 0x60) == 0x60) {
        const bool ok = requestLoadSlotMaybe(save_slot, true);
        mFlags1a50 &= ~0x40;
        return ok;
    }

    if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
        mFlags1a50 &= ~0x20;
        gdt_mgr->mBitFlags.reset(ksys::gdt::Manager::BitFlag::SuppressGimmickResetStore);
    }
    mFlags1a50 &= ~0x40;

    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr || save_mgr->mMode != 0)
        return false;

    if (mState != State::Idle)
        return false;

    mIsAutoSavePending = false;
    mFlags1a50 &= ~0x48;
    save_mgr->mLoadFileType = 0;
    if (!save_mgr->enableGdtMgrChangeOnlyMode(save_slot))
        return false;

    if (save_slot >= 0)
        mTargetSaveSlotNumber = save_slot;

    if (mSaveSlotNumber != 8) {
        reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo)
            .copyToSaveSlotInfo(&slotInfo(mSaveSlotNumber), false);
    }

    mState = State::LoadSaveSlot;
    mSaveSlotNumber = save_slot;
    mFlags38 &= ~0x2;
    if (auto* prm = ksys::PlayReportMgr::instance())
        prm->requestLoadEnd();
    return true;
}

bool SaveSystem::requestLoadE3DemoSave() {
    if (!E3Mgr::instance() || !E3Mgr::instance()->isDemoMode())
        return false;
    // The singleton is looked up again for the second test, as the vice-leader's demo variant can
    // differ from the plain demo mode checked above.
    if (E3Mgr::instance() && E3Mgr::instance()->isDemoMode1AndNotStageSelect())
        return true;

    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr || save_mgr->mMode != 0)
        return false;

    if (mState != State::Idle)
        return false;

    save_mgr->mLoadFileType = 0;

    const sead::SafeString* path = &sead::SafeString::cEmptyString;
    if (E3Mgr::instance()) {
        if (E3Mgr::instance()->isDemoMode0AndNotStageSelect()) {
            path = &sE3DemoSaveFile;
        } else if (auto* e3 = E3Mgr::instance()) {
            const s32 demo_stage = e3->getDemoStage();
            if (e3->isDemoMode2AndNotStageSelect()) {
                mDemoSaveFileName.format("%s%02d", sE3DemoSaveFileThl.cstr(), demo_stage + 1);
                path = &mDemoSaveFileName;
            }
        }
    }

    if (!save_mgr->beginLoadSaveFile(0, *path, false, false))
        return false;

    mState = State::LoadSaveSlot;
    mSaveSlotNumber = 0;
    mFlags38 &= ~0x2;
    return true;
}

bool SaveSystem::requestLoadSlotMaybe(s32 save_slot, bool finish_pending_load) {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    if (!save_mgr || save_mgr->mMode != 0)
        return false;

    if (mState != State::Idle)
        return false;

    mIsAutoSavePending = false;
    mFlags1a50 &= ~0x8;

    if (finish_pending_load) {
        mShouldUpdateAlbumInfo = false;
        if (save_mgr->completeLoad()) {
            loadAlbumPictureIndicesForSlot(mSaveSlotNumber);
            mShouldUpdateAlbumInfo = true;
            if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
                gdt_mgr->mBitFlags.set(ksys::gdt::Manager::BitFlag::RequestResetFlags);
                gdt_mgr->mResetFlags.set(ksys::gdt::Manager::ResetFlag::ResetOnBloodMoon);
            }
            return true;
        }
        mShouldUpdateAlbumInfo = true;
    }

    save_mgr->mLoadFileType = 0;
    if (!save_mgr->enableGdtMgrChangeOnlyMode(save_slot))
        return false;

    if (save_slot >= 0)
        mTargetSaveSlotNumber = save_slot;

    if (mSaveSlotNumber != 8) {
        reinterpret_cast<ui::AlbumPictureIndexTable&>(mAlbumInfo)
            .copyToSaveSlotInfo(&slotInfo(mSaveSlotNumber), false);
    }

    mState = State::LoadSaveSlot;
    mSaveSlotNumber = save_slot;
    mFlags38 &= ~0x2;
    if (auto* prm = ksys::PlayReportMgr::instance())
        prm->requestLoadEnd();
    return true;
}

// The original binary contains a second copy of isIdle(); the UI calls this one.
bool SaveSystem::isIdle_0() {
    if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
        if (save_mgr->mMode == 0)
            return mState == State::Idle;
    }
    return false;
}

bool SaveSystem::isFinishedSaving() {
    if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
        if (save_mgr->mMode == 0)
            return mState == State::Idle;
    }
    return false;
}

bool SaveSystem::loadDone() {
    if (auto* save_mgr = ksys::gdt::SaveMgr::instance()) {
        if (save_mgr->mMode == 0)
            return mState == State::Idle;
    }
    return false;
}

bool SaveSystem::isFirstLaunch() {
    return !(mFlags38 & 0x4);
}

void SaveSystem::setGameDataMgrResetFlag2() {
    if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
        gdt_mgr->mBitFlags.set(ksys::gdt::Manager::BitFlag::RequestResetFlags);
        gdt_mgr->mResetFlags.set(ksys::gdt::Manager::ResetFlag::ResetOnBloodMoon);
    }
}

void SaveSystem::setGdmFlagsBeforeStageGen() {
    if (auto* gdt_mgr = ksys::gdt::Manager::instance()) {
        gdt_mgr->mBitFlags.set(ksys::gdt::Manager::BitFlag::RequestResetFlags);
        gdt_mgr->mResetFlags.set(ksys::gdt::Manager::ResetFlag::ResetOnStageGeneration);
    }
}

void SaveSystem::noop() {}

bool SaveSystem::requestReload() {
    auto* save_mgr = ksys::gdt::SaveMgr::instance();
    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!save_mgr || !gdt_mgr)
        return false;

    save_mgr->mLoadFileType = 2;
    mFlags1a50 &= ~0x2;
    mSaveRetryCount = 0;
    mState = State::LoadSaveSlotCaptions;
    return true;
}

SaveSystem::SaveSlotInfo* SaveSystem::getSaveSlotInfo(s32 slot) {
    s32 idx = (mFlags38 & 1) ? slot : 0;
    idx = static_cast<u32>(idx) < 8 ? idx : 0;
    return &mSaveSlotInfo[idx];
}

}  // namespace uking
