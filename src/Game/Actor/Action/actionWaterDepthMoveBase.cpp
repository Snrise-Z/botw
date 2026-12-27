#include "Game/Actor/Action/actionWaterDepthMoveBase.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadStringUtil.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

namespace {

inline f32 frameRateScaledPow(f32 base) {
    if (base >= 0.0f)
        return sead::Mathf::pow(base, ksys::VFR::instance()->getDeltaFrame());
    return -sead::Mathf::pow(-base, ksys::VFR::instance()->getDeltaFrame());
}

}  // namespace

WaterDepthMoveBase::WaterDepthMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WaterDepthMoveBase::~WaterDepthMoveBase() = default;

bool WaterDepthMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

inline f32 WaterDepthMoveBase::getRelativeDepth() {
    f32 depth;
    if (mActor->getDepthInWater() > 0.0f)
        depth = mActor->getDepthInWater();
    else
        depth = getWaterSurfaceHeightBelow() - mActor->getMtx().getTranslation().y;
    return depth - *mInWaterDepth_s;
}

void WaterDepthMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    mFlags.reset(Flag::Changeable);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mCCAccessor.changeMotionType(cc, ksys::act::MotionType::Hover);
    mTargetDepth = getRelativeDepth();

    mWaterExitReactionState.mProgress = -1.0f;
    mWaterExitReactionState.mThreshold = 0.5f;
    act::initWaterExitReactionState(&mWaterExitReactionState, mActor);
}

void WaterDepthMoveBase::calc_() {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    auto* as_list = mActor->getASList();
    ai::ASHoldEvent event;
    if (ai::checkASHoldEventStart(mActor, 0x2f, &event, 0, 0))
        startUpDownMove(&event);

    if (as_list->invokeSequenceCallback(0x2f, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                        true))
        calcUpDownMove(cc);
    else
        calcWaterFloat(cc);

    if (isFinishedAS(0, 0))
        setFinished();
    act::checkWaterExitReactionMaybe(&mWaterExitReactionState, mActor);
}

void WaterDepthMoveBase::leave_() {
    mCCAccessor.resetMotionType(mActor->getCharacterController());
}

void WaterDepthMoveBase::loadParams_() {
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mWaterFloatRadius_s, "WaterFloatRadius");
    getStaticParam(&mWaterFloatCycleTime_s, "WaterFloatCycleTime");
    getStaticParam(&mASName_s, "ASName");
}

f32 WaterDepthMoveBase::getWaterSurfaceHeightBelow() {
    ksys::phys::RayCastBodyQuery raycast(nullptr, ksys::phys::GroundHit::HitAll);
    sead::Vector3f start;
    mActor->getMtx().getTranslation(start);
    sead::Vector3f end = start;
    end.y -= 10.0f;
    raycast.setStart(start);
    raycast.setEnd(end);
    raycast.enableLayer(ksys::phys::ContactLayer::EntityWater);

    if (!raycast.worldRayCast(ksys::phys::ContactLayerType::Entity))
        return 0.0f;

    sead::Vector3f hit;
    raycast.getHitPosition(&hit);
    return hit.y;
}

void WaterDepthMoveBase::startUpDownMove(ksys::as::ASEvent* event) {
    f32 depth = 0.0f;
    sead::StringUtil::tryParseF32(&depth, event->mName);
    calcUpDownMoveProfile(depth, event->mValue);
}

// NON_MATCHING: Different scheduling and registers for the independent ramp times and speed terms.
void WaterDepthMoveBase::calcUpDownMoveProfile(f32 depth, f32 duration) {
    const f32 distance = getRelativeDepth() - depth;
    mMoveSpeedY = distance / sead::Mathf::clampMin(duration, 1.0f);
    const f32 velocity_y = mActor->getVelocity().y;
    mMoveAccel = *mAccRatio_s * sead::Mathf::abs(mMoveSpeedY - velocity_y);
    const f32 pos_y = mActor->getMtx().getTranslation().y;
    mTargetY = distance + pos_y;
    mTargetDepth = depth;

    const f32 accel_ratio = *mAccRatio_s;
    const f32 brake_ratio = 1.0f - *mPosReduceRatio_s;
    f32 accel_time = 1.0f / accel_ratio;
    f32 brake_time = *mPosReduceRatio_s > 0.0f ? 1.0f / brake_ratio : 0.0f;
    if (accel_time > duration)
        accel_time = duration;
    if (accel_time + brake_time > duration)
        brake_time = duration - accel_time;
    const f32 cruise_time = duration - accel_time - brake_time;

    // Solve for a cruise speed that covers the requested distance including both ramps.
    const f32 travel = sead::Mathf::abs(distance);
    const f32 sign = distance >= 0.0f ? 1.0f : -1.0f;
    const f32 initial_speed = velocity_y * sign;
    const f32 accel_time_sq = accel_time * accel_time;
    const f32 brake_time_sq = brake_time * brake_time;
    const f32 numerator = 2.0f * travel + accel_time_sq * (initial_speed * accel_ratio) -
                          2.0f * initial_speed * accel_time;
    const f32 denominator = 2.0f * duration - 2.0f * accel_time + accel_time_sq * accel_ratio -
                            brake_ratio * brake_time_sq;
    const f32 speed = numerator / denominator;
    const f32 accel = accel_ratio * (speed - initial_speed);
    const f32 accel_distance = initial_speed * accel_time + accel_time_sq * (accel * 0.5f);
    const f32 brake_start = cruise_time * speed + accel_distance;
    mMoveSpeedY = sign * speed;
    mMoveAccel = sead::Mathf::abs(accel);
    mBrakeStartY = pos_y + (distance >= 0.0f ? brake_start : -brake_start);
}

void WaterDepthMoveBase::calcUpDownMove(ksys::phys::CharacterController* cc) {
    applyUpDownMoveVelocity(cc);
    act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatio_s);
}

void WaterDepthMoveBase::applyUpDownMoveVelocity(ksys::phys::CharacterController* cc) {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    if ((mMoveSpeedY >= 0.0f && pos.y < mBrakeStartY) ||
        (mMoveSpeedY < 0.0f && pos.y > mBrakeStartY)) {
        auto velocity = cc->getVelocity() * (1.0f / 30.0f);
        const f32 step = mMoveAccel * ksys::VFR::instance()->getDeltaFrame();
        sead::Mathf::chase(&velocity.y, mMoveSpeedY, step);
        velocity.x *= frameRateScaledPow(*mPosReduceRatio_s);
        velocity.z *= frameRateScaledPow(*mPosReduceRatio_s);
        act::setCharacterControllerFrameVelocity(cc, velocity);
    } else {
        auto velocity = cc->getVelocity() * (1.0f / 30.0f);
        const f32 brake = sead::Mathf::abs(mMoveSpeedY) * (1.0f - *mPosReduceRatio_s);
        sead::Mathf::chase(&velocity.y, 0.0f, brake * ksys::VFR::instance()->getDeltaFrame());
        velocity.x *= frameRateScaledPow(*mPosReduceRatio_s);
        velocity.z *= frameRateScaledPow(*mPosReduceRatio_s);
        act::setCharacterControllerFrameVelocity(cc, velocity);
    }
}

void WaterDepthMoveBase::calcWaterFloat(ksys::phys::CharacterController* cc) {
    applyWaterFloatVelocity(cc);
    act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatio_s);
}

void WaterDepthMoveBase::applyWaterFloatVelocity(ksys::phys::CharacterController* cc) {
    if (mTargetDepth > 0.0f) {
        auto velocity = cc->getVelocity() * (1.0f / 30.0f);
        f32 depth = 0.0f;
        if (mActor->getInWater()) {
            const f32 pos_y = mActor->getMtx().getTranslation().y;
            depth = mActor->getWaterSurfaceY() - pos_y;
        }
        ai::calcFloatVerticalSpeed(velocity.y, depth, mTargetDepth, *mInWaterDepth_s,
                                   *mWaterFloatRadius_s, *mWaterFloatCycleTime_s, -1.0f,
                                   &velocity.y);
        velocity.x *= frameRateScaledPow(*mPosReduceRatio_s);
        velocity.z *= frameRateScaledPow(*mPosReduceRatio_s);
        act::setCharacterControllerFrameVelocity(cc, velocity);
    } else {
        act::dampCharacterControllerLinearVelocity(cc, *mPosReduceRatio_s);
    }
}

}  // namespace uking::action
