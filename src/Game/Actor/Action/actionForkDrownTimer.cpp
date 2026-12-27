#include "Game/Actor/Action/actionForkDrownTimer.h"

namespace uking::action {

ForkDrownTimer::ForkDrownTimer(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkDrownTimer::~ForkDrownTimer() = default;

bool ForkDrownTimer::init_(sead::Heap* heap) {
    mMinTime = mMaxTime = *mTime_s;
    mCounter.reset(mMinTime);
    return true;
}

void ForkDrownTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkDrownTimer::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkDrownTimer::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
}

void ForkDrownTimer::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
