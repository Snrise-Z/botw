#include "Game/Actor/Action/actionMultiVacuumRotBase.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {

sead::Vector3f getUpDirection(ksys::act::Actor* actor) {
    sead::Vector3f gravity;
    uking::act::getActorGravity(&gravity, actor);
    sead::Vector3f up = -gravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

}  // namespace

// NON_MATCHING: pure codegen; the stores that initialise the members are scheduled in a different
// order. All initialised values are identical.
MultiVacuumRotBase::MultiVacuumRotBase(const InitArg& arg) : MultiVacuumBase(arg) {}

MultiVacuumRotBase::~MultiVacuumRotBase() = default;

bool MultiVacuumRotBase::init_(sead::Heap* heap) {
    return MultiVacuumBase::init_(heap);
}

void MultiVacuumRotBase::enter_(ksys::act::ai::InlineParamPack* params) {
    MultiVacuumBase::enter_(params);
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
    mRotationSpeed = mActor->getAngVelocity().length();
}

void MultiVacuumRotBase::leave_() {
    MultiVacuumBase::leave_();
}

void MultiVacuumRotBase::loadParams_() {
    MultiVacuumBase::loadParams_();
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void MultiVacuumRotBase::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    MultiVacuumBase::calc_();
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    const auto up = getUpDirection(mActor);
    sead::Vector3f dir = *mTargetPos_d;
    dir -= mActor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    ksys::VFR::lerp(&mRotationSpeed, *mRotSpd_s, 0.16f, *mRotSpd_s / 10.0f);
    uking::act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.16f, mRotationSpeed,
                                       mRotationSpeed / 10.0f);
    uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);

    // Unlike the turn, horizontal damping always uses the world vertical.
    auto* actor = mActor;
    const f32 ratio = *mPosReduceRatio_s;
    uking::act::dampHorizontalLinearVelocity(actor, -sead::Vector3f::ey, ratio);
}

}  // namespace uking::action
