#pragma once

#include <nn/os.h>

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>
#include <time/seadTickSpan.h>
#include <time/seadTickTime.h>

#include "KingSystem/Resource/resHandle.h"

namespace uking {

class E3Mgr {
    E3Mgr() = default;
    SEAD_SINGLETON_DISPOSER(E3Mgr)

public:
    bool isDemoMode() const;
    void setIsDemoMode(bool demoMode);
    bool isRidDemo() const;
    bool is2017Demo() const;

    void clearDemoStartSelected();
    void setDemoStartSelected();
    bool isDemoMode0AndNotStageSelect() const;
    bool isDemoMode1AndNotStageSelect() const;
    bool isDemoMode2AndNotStageSelect() const;
    void _auto2();
    void _auto3();

    void setDemoEndEnabled(bool enabled);

    bool isRidDemoAndDemoStartSelected() const;
    bool isRidDemoAndDemoStartSelected_() const;
    bool isRidDemoAndDemoStarted() const;

    void setDemoStage(s32 demoStage);
    void setDemoMode(s32 demoMode);

    void setDemoTimeLimit(s32 timeLimit);
    s32 resIsReady();

    s32 getDemoTimeLimit() const;
    s32 getDemoStage() const;

    bool isDemoStartSelected() const;

    void loadBuildTimeStubbed();

    void setEmptyStr();

    void setIsRidDemo(bool a2);

    /// Updates the demo play-time and demo time-limit flags.
    void updateDemoTimeouts();

private:
    bool mForceDemoMode = false;
    u32 mDemoMode = 0;
    u32 mIsDemoStartSelected = 0;
    s32 mDemoTimeLimit = 1200;
    s32 mDemoTimeLimitOverride = -2;
    sead::TickTime mTick1;
    sead::TickTime mTick2;
    sead::TickTime mTick3;
    sead::TickTime mTick4;
    sead::TickTime mTick5;
    sead::TickTime mTick6;
    u8 mIsNonRidDemo = 0;
    u8 mIsPlayTimeExceeded = 0;
    u8 mIsDemoTimeExceeded = 0;
    bool mIsRidDemo = false;
    u8 mIsDemoEndEnabled = 0;
    u8 mIsDemoActive = 1;
    u8 mIsDemoTransitionActive = 0;
    u8 mIsDemoStarted = 0;
    bool mIsRidDemo2 = false;

    sead::FixedSafeString<32> mStr;

    ksys::res::Handle mHandle;

    s32 mDemoStage = -1;
};

}  // namespace uking
