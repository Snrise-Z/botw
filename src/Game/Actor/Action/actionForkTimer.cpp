#include "Game/Actor/Action/actionForkTimer.h"

#include <random/seadGlobalRandom.h>

namespace uking::action {

ForkTimer::ForkTimer(const InitArg& arg) : ForkTimerBase(arg) {}

ForkTimer::~ForkTimer() = default;

s32 ForkTimer::getInitialTimer() {
    return static_cast<s32>(*mWaitFrame_s + static_cast<f32>(*mWaitFrameRand_s) *
                                                sead::GlobalRandom::instance()->getF32());
}

void ForkTimer::loadParams_() {
    ForkTimerBase::loadParams_();
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mWaitFrameRand_s, "WaitFrameRand");
}

}  // namespace uking::action
