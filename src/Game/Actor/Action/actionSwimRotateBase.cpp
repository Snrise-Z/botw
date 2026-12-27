#include "Game/Actor/Action/actionSwimRotateBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {

sead::Vector3f getUpDir(const ksys::phys::CharacterController* cc) {
    auto up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

}  // namespace

SwimRotateBase::SwimRotateBase(const InitArg& arg) : WaterFloatBase(arg) {}

SwimRotateBase::~SwimRotateBase() = default;

bool SwimRotateBase::init_(sead::Heap* heap) {
    return WaterFloatBase::init_(heap);
}

void SwimRotateBase::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterFloatBase::enter_(params);
    mRotSpeed.value = mRotSpeed.prev_value = mActor->getAngVelocity().length();
    act::getActorRotationMatrix2(&mRotationMtx, mActor);
    mFlags.set(Flag::Changeable);
}

void SwimRotateBase::leave_() {
    WaterFloatBase::leave_();
}

void SwimRotateBase::loadParams_() {
    WaterFloatBase::loadParams_();
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotRatio_s, "RotRatio");
}

void SwimRotateBase::calc_() {
    WaterFloatBase::calc_();
    updateVelocityAndRotation();
}

void SwimRotateBase::updateVelocityAndRotation() {
    auto* actor = mActor;
    auto* cc = actor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    const f32 delta = ksys::VFR::instance()->getDeltaFrame();
    sead::Vector3f velocity;
    cc->getVelocity(&velocity);
    const f32 ratio = sead::Mathf::pow(*mPosReduceRatio_s, delta);
    velocity.x *= ratio;
    velocity.z *= ratio;
    velocity.y = mFloatSpeedY;
    cc->setVelocity(velocity);

    const auto up = getUpDir(cc);
    act::getActorRotationMatrix(&mRotationMtx, actor);
    const auto pos = actor->getMtx().getTranslation();
    sead::Vector3f target;
    getTurnTargetPos(&target);
    sead::Vector3f dir;
    dir.setSub(target, pos);
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    mRotSpeed.lerp(*mRotSpeed_s, *mRotRatio_s, *mRotSpeed_s / 10.0f);
    mRotSpeed.updateStats();
    const f32 speed = mRotSpeed.value;
    sead::Vector3f forward;
    mActor->getMtx().getBase(forward, 2);
    ksys::util::projectOnPlane(&forward, forward, up);
    forward.normalize();
    act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, *mRotRatio_s, speed, speed / 10.0f);
    act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
}

}  // namespace uking::action
