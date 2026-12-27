#include "Game/Actor/Action/actionJumpTo.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {

sead::Vector3f getUpDir(const ksys::phys::CharacterController* cc) {
    sead::Vector3f up = -cc->mGravity;
    if (up.normalize() < sead::Mathf::epsilon())
        up = sead::Vector3f::ey;
    return up;
}

}  // namespace

// NON_MATCHING: identical instructions, but clang schedules the zero-initialization
// stores of the static/dynamic parameter members in a different order.
JumpTo::JumpTo(const InitArg& arg) : ksys::act::ai::Action(arg) {}

JumpTo::~JumpTo() = default;

bool JumpTo::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void JumpTo::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.reset(Flag::Changeable);
    auto* cc = mActor->getCharacterController();
    mInitialGravity = cc ? -(cc->mGravity.length() * cc->mGravityFactor) : 0.0f;

    if (hasStartAS())
        playStartAS();

    const auto& velocity = mActor->getAngVelocity();
    mJumpSpeedVFR.value = mJumpSpeedVFR.prev_value =
        sead::Mathf::sqrt(velocity.x * velocity.x + velocity.z * velocity.z);
    act::getActorRotationMatrix(&mRotationMtx, mActor);
    mState = State::Start;

    mFrontDir = *mTargetPos_d - mActor->getMtx().getTranslation();
    mFrontDir.y = 0.0f;
    if (auto* controller = mActor->getCharacterController())
        ksys::util::projectOnPlane(&mFrontDir, mFrontDir, getUpDir(controller));
    if (mFrontDir.x == 0.0f && mFrontDir.y == 0.0f && mFrontDir.z == 0.0f)
        mActor->getMtx().getBase(mFrontDir, 2);
    mFrontDir.normalize();
}

// NON_MATCHING: The three multiplies in normalize() have their operands reversed: this build
// multiplies the reciprocal length by each component instead of the other way around.
void JumpTo::leave_() {
    const f32 gravity = mInitialGravity;
    if (auto* cc = mActor->getCharacterController()) {
        auto dir = cc->mGravity;
        dir.normalize();
        dir *= -gravity;
        cc->setGravity(dir);
    }
}

void JumpTo::loadParams_() {
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpGravity_s, "JumpGravity");
    getStaticParam(&mPosReduceRatioOnGround_s, "PosReduceRatioOnGround");
    getStaticParam(&mRotReduceRatioOnGround_s, "RotReduceRatioOnGround");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void JumpTo::calc_() {
    ksys::act::ai::Action::calc_();
}

bool JumpTo::hasStartAS() {
    return true;
}

bool JumpTo::hasJumpingAS() {
    return true;
}

bool JumpTo::hasEndAS() {
    return true;
}

void JumpTo::updateMoveVelocity() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->setSpeed(mJumpSpeedVFR.value * 30.0f);
        act::setCharacterControllerFrontDir(cc, mFrontDir);
    }
}

void JumpTo::rotateToJumpDir() {
    if (auto* cc = mActor->getCharacterController()) {
        act::getActorRotationMatrix(&mRotationMtx, mActor);
        act::rotateMatrixTowardsDir(&mRotationMtx, mFrontDir, getUpDir(cc), true, 0.1f,
                                    sead::Mathf::pi2(), 0.0f);
        act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
    }
}

void JumpTo::applyPosReduceRatio() {
    if (auto* cc = mActor->getCharacterController()) {
        mJumpSpeedVFR *= *mPosReduceRatioOnGround_s;
        mJumpSpeedVFR.updateStats();
        cc->setSpeed(mJumpSpeedVFR.value * 30.0f);
        act::setCharacterControllerFrontDir(cc, mFrontDir);
    }
}

void JumpTo::applyRotReduceRatio() {
    if (auto* cc = mActor->getCharacterController())
        act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatioOnGround_s);
}

bool JumpTo::isWaterDepthOverParam() {
    const f32 threshold = *mInWaterDepth_s;
    if (!(threshold >= 0.0f))
        return false;
    f32 depth = 0.0f;
    if (mActor->getInWater()) {
        const f32 y = mActor->getMtx().getTranslation().y;
        depth = mActor->getWaterSurfaceY() - y;
    }
    return depth >= threshold;
}

}  // namespace uking::action
