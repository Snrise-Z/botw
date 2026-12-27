#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Sound/sndSceneBgmEmitter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

SEAD_ENUM(BgmCtrlType, None, Start, StartWithFade, Stop, StopWithFade, StopWithShortFade, Reduce,
          ReduceOff, Mute, MuteOff)
SEAD_ENUM(SeCtrlType, None, WorldMute, WorldMuteOff, EnvReduce, EnvReduceOff, TitleMute)

/// Applies BGM and sound effect control requests to the sound system.
class SceneSoundCtrl {
public:
    explicit SceneSoundCtrl(sead::Heap* heap);
    virtual ~SceneSoundCtrl();

    struct CustomDuckingArg {
        sead::SafeString target_groups;
        sead::SafeString except_groups;
        f32 volume;
        f32 fade_out_sec;
        f32 fade_in_sec;
        f32 start_delay_sec;
    };

    void setBgmSeCtrl(BgmCtrlType bgmCtrlType, SeCtrlType seCtrlType);
    bool isStartProcPending() const { return mStartProcDelay != 0; }
    void setStartProc(BgmCtrlType bgm, SeCtrlType se);
    void skipEndProc() { mSkipEndProc = true; }

    void startCustomDucking(const CustomDuckingArg& arg);
    void endCustomDucking();

private:
    struct EventEntry {
        sead::FixedSafeString<64> mEventName;
        sead::FixedSafeString<64> mEntryPointName;
        bool mIsTimeline;
    };
    KSYS_CHECK_SIZE_NX150(EventEntry, 0xb8);

    sead::SafeArray<EventEntry, 8> mEventStack;
    s32 mCurrentEventIndex = -1;
    u8 mStartProcDelay = 0;
    BgmCtrlType mStartBgmCtrl = BgmCtrlType::Reduce;
    SeCtrlType mStartSeCtrl = SeCtrlType::EnvReduce;
    bool mSkipEndProc = false;
    bool mKillSkipDucking = false;

public:
    SceneBgmEmitter mSceneBgmEmitter;  // 0x5e0

private:
    f32 mNpcVoiceResumeTimer = 0.0f;
};
KSYS_CHECK_SIZE_NX150(SceneSoundCtrl, 0x628);

}  // namespace ksys::snd
