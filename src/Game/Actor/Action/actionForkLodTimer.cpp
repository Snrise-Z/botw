#include "Game/Actor/Action/actionForkLodTimer.h"

#include <math/seadMathCalcCommon.h>

namespace uking::action {

ForkLodTimer::ForkLodTimer(const InitArg& arg) : Fork(arg), mActorTimer(mActor, 0.0f, 0.0f) {}

ForkLodTimer::~ForkLodTimer() = default;

bool ForkLodTimer::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

// NON_MATCHING: the timer's value and previous value are stored in the opposite order.
void ForkLodTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);
    if (*mWaitFrame_s > 0) {
        mActorTimer.reset(static_cast<f32>(*mWaitFrame_s));
    } else {
        mActorTimer.reset(-1.0f, 0.0f);
        setEndState();
    }
}

void ForkLodTimer::leave_() {
    Fork::leave_();
}

void ForkLodTimer::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mWaitFrame_s, "WaitFrame");
}

// NON_MATCHING: the epsilon comparison is emitted with a different but equivalent
// floating-point branch condition.
void ForkLodTimer::calc_() {
    Fork::calc_();
    if (mActorTimer.getValue() > sead::Mathf::epsilon()) {
        mActorTimer.update();
        if (mActorTimer.getValue() <= sead::Mathf::epsilon())
            setEndState();
    }
}

}  // namespace uking::action
