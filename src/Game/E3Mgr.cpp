#include "E3Mgr.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "Game/Event/eventDemoCall.h"
#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "controller/seadController.h"
#include "devenv/seadEnvUtil.h"
#include "prim/seadSafeString.h"

/* Not yet attempted:
 * E3Mgr::calc - Requires SeadController and globals
 * isFadeScreenOpen - Requires RTTI from not decompiled classes
 */

using PlacementMgr = ksys::map::PlacementMgr;

namespace uking {

bool isStageSelectState();
bool isFadeScreenOpen();

SEAD_SINGLETON_DISPOSER_IMPL(E3Mgr)

bool E3Mgr::isDemoMode() const {
    if (E3Mgr::is2017Demo()) {
        return true;
    }
    if (E3Mgr::isRidDemo()) {
        return true;
    }

    return mForceDemoMode;
}

void E3Mgr::setIsDemoMode(bool demoMode) {
    mForceDemoMode = demoMode;
    PlacementMgr::sFlags.set(PlacementMgr::MgrStaticFlags::DemoMode);
    if (!demoMode) {
        PlacementMgr::sFlags.reset(PlacementMgr::MgrStaticFlags::DemoMode);
    }
}

bool E3Mgr::is2017Demo() const {
    return sead::EnvUtil::getRomType() == "Show_2017_1st";
}

bool E3Mgr::isRidDemo() const {
    return sead::EnvUtil::getRomType() == "RID_Demo";
}

void E3Mgr::clearDemoStartSelected() {
    mIsDemoStartSelected = 0;
}

void E3Mgr::setDemoStartSelected() {
    mIsDemoStartSelected = 1;
}

bool E3Mgr::isDemoMode0AndNotStageSelect() const {
    return E3Mgr::isDemoMode() && mDemoMode == 0 && !isStageSelectState();
}

bool E3Mgr::isDemoMode1AndNotStageSelect() const {
    return E3Mgr::isDemoMode() && mDemoMode == 1 && !isStageSelectState();
}

bool E3Mgr::isDemoMode2AndNotStageSelect() const {
    return E3Mgr::isDemoMode() && mDemoMode == 2 && !isStageSelectState();
}

bool E3Mgr::isDemoStartSelected() const {
    return mIsDemoStartSelected == 1;
}

bool E3Mgr::isRidDemoAndDemoStartSelected() const {
    if (isRidDemo() && isDemoStartSelected()) {
        return true;
    }
    return false;
}

bool E3Mgr::isRidDemoAndDemoStartSelected_() const {
    if ((isRidDemo() && isDemoStartSelected())) {
        return true;
    }
    return false;
}

bool E3Mgr::isRidDemoAndDemoStarted() const {
    return isRidDemo() && mIsDemoStarted != 0;
}

s32 E3Mgr::getDemoStage() const {
    if ((isDemoMode()) && (mDemoMode == 2) && (isStageSelectState() == 0)) {
        return mDemoStage;
    }
    return -1;
}

void E3Mgr::setDemoStage(s32 demoStage) {
    mDemoStage = demoStage;
}

void E3Mgr::setDemoMode(s32 demoMode) {
    mDemoMode = demoMode;
}

void E3Mgr::setDemoTimeLimit(s32 timeLimit) {
    mDemoTimeLimit = timeLimit;
}

s32 E3Mgr::getDemoTimeLimit() const {
    return mDemoTimeLimit;
}

void E3Mgr::loadBuildTimeStubbed() {
    ksys::res::LoadRequest req;

    req.mIsBootUpResource = true;
    req.mIsOnDemandLoad = true;
    req.mLoadCompressed = true;
    req.mRequester = "E3Mgr";
    req.mPath = "System/BuildTime.txt";
}

s32 E3Mgr::resIsReady() {
    return true;
}

void E3Mgr::setEmptyStr() {
    mStr = sead::SafeStringBase<char>::cEmptyString;
}

void E3Mgr::setIsRidDemo(bool a2) {
    if (isRidDemo()) {
        mIsRidDemo2 = a2;
    }
}

void E3Mgr::setDemoEndEnabled(bool enabled) {
    mIsDemoEndEnabled = enabled;
}

void E3Mgr::_auto2() {
    E3Mgr::_auto3();
    mIsDemoActive = 0;
}

//! TODO : this should be a real struct
struct Dummy {
    char _0[0xA00];
    u32 a00;
};

extern Dummy* test;

void E3Mgr::_auto3() {
    bool isDemo;

    mIsDemoTimeExceeded = 0;
    mIsNonRidDemo = 0;
    mIsPlayTimeExceeded = 0;
    mIsDemoTransitionActive = 0;
    mIsDemoStarted = 0;
    mIsRidDemo = false;
    mIsRidDemo2 = false;

    if (!isRidDemo() || !mIsDemoEndEnabled) {
        mTick1.setNow();
    }
    mTick2.setNow();
    mTick3.setNow();
    mTick4.setNow();
    mDemoTimeLimitOverride = -2;
    isDemo = E3Mgr::isDemoMode();
    if (isDemo) {
        if (test)
            test->a00 |= 0x40;
    }
}

void E3Mgr::updateDemoTimeouts() {
    s32 limit = mDemoTimeLimit;
    if (mDemoTimeLimitOverride > -2)
        limit = mDemoTimeLimitOverride;
    if (limit < 0)
        return;

    if (!isRidDemo()) {
        const auto idle_frames = ksys::frm::SeadController::getInstance()->getIdleFrame();
        const bool fading = isFadeScreenOpen();
        const bool timeline = event::eventMgrIsActiveEventTimeline();
        if (fading || idle_frames == 0 || timeline)
            mTick2.setNow();

        if (mTick2.diffToNow().toS64() / sead::TickSpan::cFrequency >= 120) {
            if (isRidDemo())
                mIsRidDemo = true;
            else
                mIsPlayTimeExceeded = true;
        }
    }

    if (limit <= mTick1.diffToNow().toS64() / sead::TickSpan::cFrequency)
        mIsDemoTimeExceeded = true;
}

}  // namespace uking
