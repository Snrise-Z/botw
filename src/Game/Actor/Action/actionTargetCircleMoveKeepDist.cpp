#include "Game/Actor/Action/actionTargetCircleMoveKeepDist.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

TargetCircleMoveKeepDist::TargetCircleMoveKeepDist(const InitArg& arg) : TargetCircle(arg) {}

TargetCircleMoveKeepDist::~TargetCircleMoveKeepDist() = default;

bool TargetCircleMoveKeepDist::init_(sead::Heap* heap) {
    return TargetCircle::init_(heap);
}

// NON_MATCHING: the compiler reorders the loads of the target position and the actor transform and
// keeps the resulting values in different registers; the instruction sequence and the stack frame
// are otherwise identical.
void TargetCircleMoveKeepDist::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    const f32 dx = mTargetPos_d->x - pos.x;
    const f32 dz = mTargetPos_d->z - pos.z;
    const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);
    mRadius = sead::Mathf::max(*mRotDist_s, distance);

    TargetCircle::enter_(params);
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
}

void TargetCircleMoveKeepDist::leave_() {
    TargetCircle::leave_();
}

void TargetCircleMoveKeepDist::loadParams_() {
    TargetCircle::loadParams_();
    getStaticParam(&mASName_s, "ASName");
}

void TargetCircleMoveKeepDist::calc_() {
    TargetCircle::calc_();
}

f32 TargetCircleMoveKeepDist::getCircleRadius() {
    return mRadius;
}

}  // namespace uking::action
