#include "Game/Actor/Action/actionAnmDrivenHoverTurn.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

// NON_MATCHING: the speed is cleared before the parameters, changing which pointers are stored in
// pairs.
AnmDrivenHoverTurn::AnmDrivenHoverTurn(const InitArg& arg) : AnmDrivenHoverBase(arg) {}

AnmDrivenHoverTurn::~AnmDrivenHoverTurn() = default;

bool AnmDrivenHoverTurn::init_(sead::Heap* heap) {
    return AnmDrivenHoverBase::init_(heap);
}

void AnmDrivenHoverTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    AnmDrivenHoverBase::enter_(params);
    act::getActorRotationMatrix(&mRotationMtx, mActor);
    mRotationSpeed = mActor->getAngVelocity().y;
}

void AnmDrivenHoverTurn::leave_() {
    AnmDrivenHoverBase::leave_();
}

void AnmDrivenHoverTurn::loadParams_() {
    AnmDrivenHoverBase::loadParams_();
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mRotAccRatio_s, "RotAccRatio");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the negated gravity is spilled instead of the target, and the rotation speed
// parameter pointer is reloaded after the frame delta lookup.
void AnmDrivenHoverTurn::calc_() {
    AnmDrivenHoverBase::calc_();

    const auto pos = mActor->getMtx().getTranslation();
    sead::Vector3f up;
    act::getActorGravity(&up, mActor);
    up.negate();
    if (up.normalize() < sead::Mathf::epsilon())
        up.set(sead::Vector3f::ey);

    auto dir = *mTargetPos_d - pos;
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    const f32 step = *mRotSpeed_s * *mRotAccRatio_s * ksys::VFR::instance()->getDeltaFrame();
    sead::Mathf::chase(&mRotationSpeed, *mRotSpeed_s, step);
    act::getActorRotationMatrix(&mRotationMtx, mActor);
    act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, *mBaseRotRatio_s, mRotationSpeed,
                                0.0f);
    act::setActorRotationMatrix(&mRotationMtx, mActor);

    sead::Vector3f front;
    mActor->getMtx().getBase(front, 2);
    ksys::util::projectOnPlane(&front, front, up);
    front.normalize();
    if (dir.dot(front) >= sead::Mathf::cos(*mFinRotate_s))
        setFinished();
}

}  // namespace uking::action
