#include "Game/Actor/Action/actionTakeoffFromCeilLookTarget.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

TakeoffFromCeilLookTarget::TakeoffFromCeilLookTarget(const InitArg& arg)
    : TakeoffFromCeilLook(arg) {}

TakeoffFromCeilLookTarget::~TakeoffFromCeilLookTarget() = default;

bool TakeoffFromCeilLookTarget::init_(sead::Heap* heap) {
    return TakeoffFromCeilLook::init_(heap);
}

void TakeoffFromCeilLookTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    TakeoffFromCeilLook::enter_(params);
}

void TakeoffFromCeilLookTarget::leave_() {
    TakeoffFromCeilLook::leave_();
}

void TakeoffFromCeilLookTarget::loadParams_() {
    TakeoffFromCeilLook::loadParams_();
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the direction, gravity and up vectors are assigned to different stack slots and
// the gravity components are reloaded instead of being kept in callee-saved registers, so the
// instruction schedule differs; every value, call and branch is identical.
void TakeoffFromCeilLookTarget::calc_() {
    sead::Vector3f dir = *mTargetPos_d;
    dir -= mActor->getMtx().getTranslation();

    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, mActor);
    const f32 gravity_length = gravity.length();
    sead::Vector3f up = -gravity;
    if (gravity_length > 0.0f)
        up *= 1.0f / gravity_length;
    if (gravity_length < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    mDir = dir;
    TakeoffFromCeilLook::calc_();
}

}  // namespace uking::action
