#include "Game/Actor/Action/actionJumpToTargetFromWater.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

JumpToTargetFromWater::JumpToTargetFromWater(const InitArg& arg) : JumpTo(arg) {}

JumpToTargetFromWater::~JumpToTargetFromWater() = default;

bool JumpToTargetFromWater::init_(sead::Heap* heap) {
    return JumpTo::init_(heap);
}

void JumpToTargetFromWater::enter_(ksys::act::ai::InlineParamPack* params) {
    mCCAccessor.saveMotionType(getActor()->getCharacterController());
    JumpTo::enter_(params);
}

void JumpToTargetFromWater::leave_() {
    JumpTo::leave_();
    mCCAccessor.resetMotionType(getActor()->getCharacterController());
}

void JumpToTargetFromWater::loadParams_() {
    JumpTo::loadParams_();
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mPreJumpAS_s, "PreJumpAS");
    getStaticParam(&mJumpAS_s, "JumpAS");
    getStaticParam(&mLandAS_s, "LandAS");
}

void JumpToTargetFromWater::calc_() {
    JumpTo::calc_();
}

// NON_MATCHING: the operands of the water depth subtraction are assigned to the opposite
// floating-point registers, and the stores that build the velocity vector are scheduled
// differently.
void JumpToTargetFromWater::applyPosReduceRatio() {
    if (!isWaterDepthOverParam()) {
        JumpTo::applyPosReduceRatio();
        return;
    }

    auto* cc = getActor()->getCharacterController();
    if (!cc)
        return;

    auto* actor = getActor();
    f32 vertical_speed;
    uking::ai::calcFloatVerticalSpeed(
        actor->getVelocity().y,
        actor->getInWater() ? actor->getWaterSurfaceY() - actor->getMtx().getTranslation().y : 0.0f,
        *mFloatDepth_s, *mInWaterDepth_s, *mFloatRadius_s, *mFloatCycleTime_s, -1.0f,
        &vertical_speed);

    mJumpSpeedVFR *= *mPosReduceRatioOnGround_s;
    mJumpSpeedVFR.updateStats();

    sead::Vector3f velocity;
    velocity.x = mJumpSpeedVFR.value * mFrontDir.x;
    velocity.y = vertical_speed;
    velocity.z = mJumpSpeedVFR.value * mFrontDir.z;
    uking::act::setCharacterControllerFrameVelocity(cc, velocity);
}

void JumpToTargetFromWater::playStartAS() {
    playAS(mPreJumpAS_s.cstr(), false, 0, 0, -1.0f);
}

void JumpToTargetFromWater::playJumpingAS() {
    playAS(mJumpAS_s.cstr(), false, 0, 0, -1.0f);
}

void JumpToTargetFromWater::playEndAS() {
    playAS(mLandAS_s.cstr(), false, 0, 0, -1.0f);
}

// NON_MATCHING: the components of the position vector are merged into paired stores instead of
// being stored one by one, the water depth subtraction uses the opposite floating-point
// registers, and the gravity scaling and velocity vector stores are scheduled differently.
void JumpToTargetFromWater::startJump() {
    auto* actor = getActor();
    sead::Vector3f gravity;
    const sead::Vector3f pos = actor->getMtx().getTranslation();

    const f32 height =
        *mJumpHeight_s + (actor->getInWater() ? actor->getWaterSurfaceY() - pos.y : 0.0f);

    uking::act::getActorGravity(&gravity, actor);
    gravity *= 0.0011111111f;

    f32 jump_speed;
    f32 jump_time;
    uking::act::calcJumpSpeedAndTimeForHeight(height, &jump_speed, &jump_time, &pos, mTargetPos_d,
                                              &gravity);
    const f32 vertical_speed = uking::act::calcJumpSpeedForHeightMaybe(height, &gravity);

    mJumpSpeedVFR.value = mJumpSpeedVFR.prev_value = jump_speed;
    mJumpSpeedVFR.updateStats();

    sead::Vector3f velocity;
    velocity.x = jump_speed * mFrontDir.x;
    velocity.y = vertical_speed;
    velocity.z = jump_speed * mFrontDir.z;

    if (auto* cc = getActor()->getCharacterController()) {
        uking::act::ensureInAirState(cc);
        uking::act::setCharacterControllerFrameVelocity(cc, velocity);
    }
}

void JumpToTargetFromWater::onLand() {
    if (!isWaterDepthOverParam())
        return;

    if (auto* cc = getActor()->getCharacterController())
        uking::act::ensureFreeMovingState(cc);
}

}  // namespace uking::action
