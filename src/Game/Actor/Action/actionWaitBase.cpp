#include "Game/Actor/Action/actionWaitBase.h"

#include <random/seadGlobalRandom.h>

namespace uking::action {

WaitBase::WaitBase(const InitArg& arg) : StopBase(arg) {}

// NON_MATCHING: the compiler loads the random instance and the two static parameters in a
// different order and assigns them to different registers; the computed value and the timer setup
// are identical.
void WaitBase::enter_(ksys::act::ai::InlineParamPack* params) {
    StopBase::enter_(params);

    const s32 time =
        *mTime_s + static_cast<s32>(sead::GlobalRandom::instance()->getU32(*mTimeRand_s));
    mTimer.reset(static_cast<f32>(time));
    mFlags.set(Flag::Changeable);
}

void WaitBase::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

void WaitBase::calc_() {
    StopBase::calc_();

    if (*mTime_s < 1)
        return;

    if (mTimer.value <= sead::Mathf::epsilon()) {
        setFinished();
        return;
    }

    mTimer.update();
}

}  // namespace uking::action
