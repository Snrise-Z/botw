#include "Game/Actor/Action/actionWaitTimer.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/System/Timer.h"

namespace uking::action {

WaitTimer::WaitTimer(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaitTimer::~WaitTimer() = default;

bool WaitTimer::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void WaitTimer::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer = static_cast<f32>(*mWaitFrame_s);
    mFlags.set(Flag::Changeable);
}

bool WaitTimer::reenter_(ksys::act::ai::ActionBase* other, bool x) {
    if (!ksys::act::ai::ActionBase::reenter_(other, true))
        return false;

    auto* other_action = static_cast<WaitTimer*>(sead::DynamicCast<ksys::act::ai::Action>(other));
    if (!other_action)
        return false;

    mTimer = other_action->mTimer;
    return true;
}

void WaitTimer::leave_() {
    ksys::act::ai::Action::leave_();
}

void WaitTimer::loadParams_() {
    getStaticParam(&mWaitFrame_s, "WaitFrame");
}

void WaitTimer::calc_() {
    ksys::Timer::update(&mTimer, -1.0f);
    if (mTimer <= 0.0f)
        setFinished();
}

}  // namespace uking::action
