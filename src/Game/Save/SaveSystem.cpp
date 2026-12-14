#include "Game/Save/SaveSystem.h"

#include "Game/AOC/aocHardModeManager.h"
#include "Game/E3Mgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSaveMgr.h"
#include "KingSystem/GameData/gdtSpecialFlagNames.h"
#include "KingSystem/GameData/gdtTriggerParam.h"

namespace uking::ui {
void resetSaveState();
}  // namespace uking::ui

namespace ksys::ui {
void showLoadSaveIcon_0(bool enabled);
}  // namespace ksys::ui

namespace uking {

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

}  // namespace uking
