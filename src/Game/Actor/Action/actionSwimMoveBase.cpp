#include "Game/Actor/Action/actionSwimMoveBase.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actOnGroundContact.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

// NON_MATCHING: the compiler emits the member zero-initializations in a different order.
SwimMoveBase::SwimMoveBase(const InitArg& arg) : WaterFloatBase(arg) {}

bool SwimMoveBase::init_(sead::Heap* heap) {
    return WaterFloatBase::init_(heap);
}

// NON_MATCHING: codegen only. The compiler uses the opposite form of the conditional select for
// the rotation speed clamp and copies the target position into #mTargetDir with separate word
// stores instead of the merged stores the original uses; the same values are computed and the
// same calls are made in the same order.
void SwimMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterFloatBase::enter_(params);

    auto* actor = mActor;
    auto* cc = actor->getCharacterController();
    if (!cc)
        return;

    const sead::Vector3f& velocity = actor->getVelocity();
    mSpeedVFR.value = mSpeedVFR.prev_value =
        sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);

    uking::act::getActorRotationMatrix2(&mRotationMtx, actor);

    mMaxRotSpeed = sead::Mathf::min(actor->getAngVelocity().length(), *mRotSpeed_s);

    mTargetDir = *mTargetPos_d;
    mTargetDir -= actor->getMtx().getTranslation();
    mTargetDir.normalize();

    cc->resetMovementState();
    uking::act::setCharacterControllerMoveSpeedPerFrame(cc, mSpeedVFR.value);

    mTimer.reset(0.0f, 1.0f);
    mFlags.set(Flag::Changeable);
}

void SwimMoveBase::leave_() {
    WaterFloatBase::leave_();
}

void SwimMoveBase::loadParams_() {
    WaterFloatBase::loadParams_();
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: codegen only. The compiler negates each gravity component and spills it to the
// stack before computing the up direction's length, and keeps the target direction and its
// distance in different registers, so the frame layout and register allocation differ; the same
// values are computed and the same calls are made in the same order.
void SwimMoveBase::calc_() {
    WaterFloatBase::calc_();

    auto* actor = mActor;
    auto* cc = actor->getCharacterController();
    if (!cc)
        return;

    uking::act::getActorRotationMatrix2(&mRotationMtx, actor);

    const f32 finDist = *mFinRadius_s + uking::act::getWeaponAttackRange(actor, *mWeaponIdx_s);

    sead::Vector3f up_dir = -cc->mGravity;
    if (up_dir.normalize() < sead::Mathf::epsilon())
        up_dir = sead::Vector3f::ey;

    sead::Vector3f dir = *mTargetPos_d - actor->getMtx().getTranslation();
    ksys::util::projectOnPlane(&dir, dir, up_dir);
    const f32 dist = dir.normalize();

    sead::Vector3f front_dir = actor->getMtx().getBase(2);
    ksys::util::projectOnPlane(&front_dir, front_dir, up_dir);
    front_dir.normalize();

    mTargetDir = dir;

    if (uking::act::hasSteepContact(actor, false) &&
        dir.dot(uking::act::getSteepContact(actor, 0)->separatingNormal) < 0.0f) {
        mTimer.update();
        if (mTimer.value > 20.0f) {
            setFailed();
            return;
        }
    } else {
        mTimer.reset(0.0f, 1.0f);
    }

    ksys::VFR::lerp(&mMaxRotSpeed, *mRotSpeed_s, *mBaseRotRatio_s);

    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;

    uking::act::rotateMatrixTowardsDir2(&mRotationMtx, dir, up, true, *mBaseRotRatio_s,
                                        mMaxRotSpeed, mMaxRotSpeed * 0.25f);

    mMaxRotSpeed = sead::Mathf::min(mMaxRotSpeed, actor->getAngVelocity().length());

    sead::Vector3f axis;
    f32 angle;
    ksys::util::calcRotationAxisAndAngle(&axis, &angle, front_dir, dir, sead::Vector3f::ey);

    updateMoveSpeed(angle, *mRotSpeed_s, *mSpeed_s, finDist, dist);

    sead::Vector3f velocity =
        actor->getMtx().getBase(2) * (mSpeedVFR.value * 30.0f) + up * mFloatSpeedY;
    cc->setVelocity(velocity);

    uking::act::setCharacterControllerRotationMatrix2(&mRotationMtx, cc);

    if (dist < finDist && (mTargetDir.dot(dir) >= -0.8660254f || angle < *mFinRotate_s))
        setFinished();
}

void SwimMoveBase::updateMoveSpeed(f32 targetSpeed, f32 speed, f32 maxSpeed, f32 floatDepth,
                                   f32 minSpeed) {
    if (speed * 2.5f < targetSpeed) {
        mSpeedVFR.chase(maxSpeed * 0.5f, maxSpeed * 0.05f);
        mSpeedVFR.setToMin(minSpeed);
    } else if (minSpeed < floatDepth) {
        mSpeedVFR.chase(0.0f, maxSpeed * 0.1f);
    } else {
        if (2.0f * maxSpeed + floatDepth > minSpeed)
            mSpeedVFR.chase(maxSpeed * 0.5f, maxSpeed * 0.1f);
        else
            mSpeedVFR.chase(maxSpeed, maxSpeed * 0.1f);
        mSpeedVFR.setToMin(minSpeed);
    }

    mSpeedVFR.updateStats();
}

}  // namespace uking::action
