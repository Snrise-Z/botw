#include "Game/Actor/Action/actionStopBase.h"

#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"

namespace uking::action {

StopBase::StopBase(const InitArg& arg) : ActionEx(arg) {}

void StopBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionEx::enter_(params);
    mFlags.set(Flag::Changeable);
}

void StopBase::leave_() {
    ActionEx::leave_();
}

void StopBase::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
}

// NON_MATCHING: the three multiplications that scale the gravity are assigned to different
// temporaries; the values computed and stored are identical.
void StopBase::calc_() {
    auto* actor = mActor;
    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, actor);
    gravity = gravity * (1.0f / 900.0f);
    uking::act::dampHorizontalLinearVelocity(actor, gravity, *mPosReduceRatio_s);
    uking::act::reduceAngularVelocityByRatio(actor, *mAngReduceRatio_s);
}

}  // namespace uking::action
