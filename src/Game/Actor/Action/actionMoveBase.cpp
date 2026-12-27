#include "Game/Actor/Action/actionMoveBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

MoveBase::MoveBase(const InitArg& arg) : ActionEx(arg) {}

void MoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    const auto& velocity = mActor->getVelocity();
    mMoveSpeed = sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    act::getActorRotationMatrix2(&mRotationMtx, mActor);
    const f32 speed = mActor->getAngVelocity().length();
    mRotationSpeed = speed > *mRotSpd_s ? *mRotSpd_s : speed;
    mTargetDir.set(*mTargetPos_d);
    mTargetDir -= mActor->getMtx().getTranslation();
    mTargetDir.normalize();
    cc->resetMovementState();
    act::setCharacterControllerMoveSpeedPerFrame(cc, mMoveSpeed);
    mBlockedTimer.reset(0.0f, 1.0f);
    mFlags.set(Flag::Changeable);
}

void MoveBase::leave_() {
    ActionEx::leave_();
}

void MoveBase::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mWallHitLimitTime_s, "WallHitLimitTime");
    getStaticParam(&mMoveAngCliffLimitTime_s, "MoveAngCliffLimitTime");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
    getStaticParam(&mFollowGround_s, "FollowGround");
    getStaticParam(&mIgnoreLastCurve_s, "IgnoreLastCurve");
    getStaticParam(&mIgnoreDecelerationFrontCliff_s, "IgnoreDecelerationFrontCliff");
    getStaticParam(&mIgnoreMoveDirCoHit_s, "IgnoreMoveDirCoHit");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void MoveBase::calc_() {
    ActionEx::calc_();
}

// NON_MATCHING: all three acceleration cases share the absolute speed difference calculation;
// the final per-frame limit is applied with a conditional store instead of a select.
void MoveBase::updateSpeed(f32* speed, f32 current_speed, f32 finish_dist, f32 distance, f32 angle,
                           bool cliff_ahead, bool facing_wall) {
    if (cliff_ahead && !facing_wall && !*mIgnoreDecelerationFrontCliff_s) {
        ksys::VFR::multiply(speed, 0.4f);
    } else {
        const bool turning = angle > 0.0f && !*mIgnoreLastCurve_s;
        f32 target;
        f32 acceleration;
        if (turning && *mRotSpd_s > 0.0f && distance / angle < *mSpeed_s / *mRotSpd_s) {
            target = *mRotSpd_s * distance * 0.5f;
            acceleration = 0.5f;
        } else if (turning && *mRotSpd_s * 2.5f < angle) {
            target = *mSpeed_s * 0.5f;
            acceleration = 0.05f;
        } else {
            target = *mSpeed_s;
            if (target * 2.0f + finish_dist > distance)
                target *= 0.5f;
            acceleration = *mAccRatio_s;
        }
        const f32 step = acceleration * sead::Mathf::abs(current_speed - target);
        sead::Mathf::chase(speed, target, step * ksys::VFR::instance()->getDeltaFrame());
    }

    const f32 max_speed = distance / ksys::VFR::instance()->getDeltaFrame();
    if (*speed > max_speed)
        *speed = max_speed;
}

void MoveBase::getMoveDir(sead::Vector3f* out) {
    mActor->getMtx().getBase(*out, 2);
    out->normalize();
    out->y = 0.0f;
    out->normalize();
}

f32 MoveBase::getObstacleCheckDist() {
    return 2.0f;
}

// NON_MATCHING: the gravity fallback is normalized on the stack rather than in registers. The
// original also prepares an unused flag before the four-argument matrix construction call.
void MoveBase::rotateToMoveDir(ksys::phys::CharacterController* controller,
                               const sead::Vector3f& dir) {
    act::getActorRotationMatrix2(&mRotationMtx, mActor);
    const f32 ratio = *mBaseRotRatio_s;
    const f32 target_speed = *mRotSpd_s;
    ksys::VFR::lerp(&mRotationSpeed, target_speed, ratio);

    sead::Vector3f up;
    if (!*mFollowGround_s || !controller->getGroundNormalMaybe(&up)) {
        up = -controller->mGravity;
        if (up.normalize() < sead::Mathf::epsilon())
            up.set(sead::Vector3f::ey);
    }

    sead::Matrix34f target;
    ksys::util::makeMtxFromForwardAndUp(&target, dir, up, sead::Vector3f::zero);
    act::rotateMtx33TowardsMtx34Eased2(&mRotationMtx, target, ratio, mRotationSpeed,
                                       mRotationSpeed * 0.25f);
    const f32 speed = mActor->getAngVelocity().length();
    if (mRotationSpeed > speed)
        mRotationSpeed = speed;
    act::setCharacterControllerRotationMatrix2(&mRotationMtx, controller);
}

}  // namespace uking::action
