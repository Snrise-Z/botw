#include "Game/Actor/Horse/AI/aiWildHorseDefWanderAI.h"

#include <random/seadGlobalRandom.h>
#include "KingSystem/System/Timer.h"

namespace uking::ai {

WildHorseDefWanderAI::WildHorseDefWanderAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WildHorseDefWanderAI::~WildHorseDefWanderAI() = default;

bool WildHorseDefWanderAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

inline void WildHorseDefWanderAI::updateWaitTime() {
    const f32 min = *mMinWaitTime_s;
    const f32 max = *mMaxWaitTime_s;
    mWaitTime = sead::GlobalRandom::instance()->getF32Range(min, max);
}

inline void WildHorseDefWanderAI::beginWait(uking::act::WildHorseMgr* mgr) {
    updateWaitTime();
    mState = 0;
    if (mgr)
        mgr->release(&mEntry);
    changeChild("待機");
}

inline void WildHorseDefWanderAI::beginMove() {
    mState = 2;
    changeChild("移動");
}

void WildHorseDefWanderAI::enter_(ksys::act::ai::InlineParamPack* params) {
    updateWaitTime();
    mState = 0;
    changeChild("待機");
}

void WildHorseDefWanderAI::leave_() {
    if (auto* mgr = uking::act::WildHorseMgr::instance())
        mgr->release(&mEntry);
}

// NON_MATCHING: pure codegen difference. The inlined WildHorseMgr::request/release code is
// allocated different registers (x8/x9/x10 in the original vs x20/x21 here) and the original
// re-materialises &mEntry in the release paths, making it a couple of instructions longer; the
// `mWaitTime > 0.0f` test is also encoded as b.hi rather than b.gt. The logic is identical.
void WildHorseDefWanderAI::calc_() {
    auto* mgr = uking::act::WildHorseMgr::instance();
    auto* child = getCurrentChild();
    ksys::Timer::update(&mWaitTime, -1.0f);

    if (!child || child->isFinished() || child->isFailed()) {
        if (mgr && !mgr->request(&mEntry)) {
            beginWait(mgr);
            return;
        }

        const f32 change_rate = *mChangeWaitRate_s;
        if (sead::GlobalRandom::instance()->getF32() < change_rate)
            beginWait(mgr);
        else
            beginMove();
        return;
    }

    if (!child->isChangeable())
        return;

    switch (mState) {
    case 0: {
        if (mWaitTime > 0.0f)
            return;
        const f32 change_rate = *mChangeWaitRate_s / 5.0f;
        if (sead::GlobalRandom::instance()->getF32() < change_rate) {
            updateWaitTime();
        } else if (mgr) {
            mgr->request(&mEntry);
            mState = 1;
        } else {
            beginMove();
        }
        break;
    }
    case 1:
        if (!mgr || mgr->request(&mEntry))
            beginMove();
        break;
    case 2:
        if (mgr && !mgr->request(&mEntry))
            beginWait(mgr);
        break;
    }
}

void WildHorseDefWanderAI::loadParams_() {
    getStaticParam(&mChangeWaitRate_s, "ChangeWaitRate");
    getStaticParam(&mMaxWaitTime_s, "MaxWaitTime");
    getStaticParam(&mMinWaitTime_s, "MinWaitTime");
}

}  // namespace uking::ai
