#include "Game/Actor/Action/actionBirdEscape.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

namespace {

// Turn along the shortest arc, leaving the rotation at identity for opposite directions.
inline sead::Quatf limitedRotation(const sead::Vector3f& dir, const sead::Vector3f& target,
                                   f32 limit) {
    const f32 dot = dir.dot(target);
    sead::Quatf rotation;
    if (dot + 1.0f <= sead::Mathf::epsilon()) {
        rotation.makeUnit();
    } else {
        const auto axis = dir.cross(target);
        const f32 cos_limit = sead::Mathf::cos(limit);
        f32 scale;
        f32 w;
        if (cos_limit > dot) {
            const f32 s = sead::Mathf::sqrt(2.0f * (1.0f + cos_limit));
            const f32 inv_s = 1.0f / s;
            const f32 sin_limit = sead::Mathf::sin(limit);
            scale = inv_s * (sin_limit / sead::Mathf::sqrt(1.0f - dot * dot));
            w = s * 0.5f;
        } else {
            const f32 s = sead::Mathf::sqrt(2.0f * (1.0f + dot));
            scale = 1.0f / s;
            w = s * 0.5f;
        }
        rotation.set(w, axis.x * scale, axis.y * scale, axis.z * scale);
    }
    return rotation;
}

inline void turnTowards(sead::Vector3f* dir, const sead::Vector3f& target, f32 limit) {
    dir->rotate(limitedRotation(*dir, target, limit));
    dir->normalize();
}

f32 approach(f32 current, f32 target, f32 rate, f32 max_step, f32 min_step) {
    const f32 diff = target - current;
    const f32 distance = sead::Mathf::abs(diff);
    if (distance <= min_step)
        return target;
    if (distance * rate > max_step)
        return current + (diff < 0.0f ? -max_step : max_step);
    if (distance * rate < min_step)
        return current + (diff < 0.0f ? -min_step : min_step);
    return current + diff * rate;
}

}  // namespace

// NON_MATCHING: The address of the controller accessor is saved across parameter clearing,
// which needs an extra saved register and moves the temporary used to initialize mSpeed.
BirdEscape::BirdEscape(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BirdEscape::~BirdEscape() = default;

bool BirdEscape::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: The clamped and unrestricted pitch rotations share their final axis scaling,
// and the compiler combines different pairs of stores when resetting the timers.
void BirdEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* controller = mActor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }
    mCCAccessor.changeMotionType(controller, ksys::act::MotionType::Hover);

    mActor->getMtx().getTranslation(mStartPos);
    mStartDir = mActor->getMtx().getBase(2);
    mStartDir.y = 0.0f;
    mStartDir.normalize();

    // The target query does not supply the turn direction. A vertical start leaves the
    // horizontal heading and its saved copy at zero, keeping the takeoff ramp enabled.
    auto dir = mStartDir;
    if (ai::hasEnemyTarget(mActor))
        ai::getEnemyTargetPos(mActor);
    mPitchLimit = 0.0f;
    mEaseTakeoff = true;
    if (dir.dot(mStartDir) > 0.0f) {
        mEaseTakeoff = false;
        dir = mStartDir;
    }
    mLateralDir = mStartDir.cross(sead::Vector3f(0.0f, 1.0f, 0.0f));

    const f32 angle = *mTargetTurnAngle_s * (s32(sead::GlobalRandom::instance()->getU32() & 2) - 1);
    sead::Matrix33f turn;
    turn.makeR({0.0f, angle, 0.0f});
    mTargetDir.setRotated(turn, dir);
    mTargetDir.normalize();
    turnTowards(&mTargetDir, sead::Vector3f::ey, *mTargetUpperAngle_s);

    mTargetHeight =
        sead::GlobalRandom::instance()->getF32Range(*mTargetHeightMin_s, *mTargetHeightMax_s);
    mEscapeWidth = sead::GlobalRandom::instance()->getF32Range(*mTargetEscapeWidthMin_s,
                                                               *mTargetEscapeWidthMax_s);
    act::setCharacterControllerFrontDir(controller, mStartDir);
    controller->setSpeed(0.0f);
    mTargetSpeed =
        sead::GlobalRandom::instance()->getF32Range(*mMoveSpeedMin_s, *mMoveSpeedMax_s) * 30.0f;
    mSpeed.value = mSpeed.prev_value = 0.0f;
    mTurnSpeed.value = mTurnSpeed.prev_value = 0.0f;
    mGroundHitDelay.reset(60.0f);

    playAS("TakeOff", true, 0, 0, -1.0f);
    if (mEaseTakeoff) {
        const f32 end_frame =
            mActor->getASList()->getSequenceValue(0, 0, ksys::as::getSlotEndFrame, 0);
        // A nonzero end frame gives a one-frame ramp; zero is retained as-is.
        mTakeoffDuration = end_frame != 0.0f ? 1.0f : end_frame;
        mTakeoffTimer.reset(mTakeoffDuration);
    }
}

void BirdEscape::leave_() {
    mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(mActor));
}

void BirdEscape::loadParams_() {
    getStaticParam(&mMoveSpeedMax_s, "MoveSpeedMax");
    getStaticParam(&mMoveSpeedMin_s, "MoveSpeedMin");
    getStaticParam(&mTurnSpeed_s, "TurnSpeed");
    getStaticParam(&mInterpolateFrameForMaxSpeed_s, "InterpolateFrameForMaxSpeed");
    getStaticParam(&mTargetEscapeWidthMax_s, "TargetEscapeWidthMax");
    getStaticParam(&mTargetEscapeWidthMin_s, "TargetEscapeWidthMin");
    getStaticParam(&mTargetHeightMax_s, "TargetHeightMax");
    getStaticParam(&mTargetHeightMin_s, "TargetHeightMin");
    getStaticParam(&mTargetTurnAngle_s, "TargetTurnAngle");
    getStaticParam(&mContinueEscapeDistanceXZ_s, "ContinueEscapeDistanceXZ");
    getStaticParam(&mAdditionalWidth_s, "AdditionalWidth");
    getStaticParam(&mTargetUpperAngle_s, "TargetUpperAngle");
    getStaticParam(&mStartReduceHeightRate_s, "StartReduceHeightRate");
}

// NON_MATCHING: The speed quotient is computed before the takeoff ramp. The turn paths
// share their axis scaling and spill different components of the cross product.
void BirdEscape::calc_() {
    auto* actor = mActor;
    auto* controller = actor->getCharacterController();
    if (!controller) {
        setFailed();
        return;
    }
    if (actor->getASList()->isASFinished(0, 0))
        playAS("Fly", true, 0, 0, -1.0f);

    mGroundHitDelay.update();
    if (mGroundHitDelay.value <= sead::Mathf::epsilon() && controller->hasGroundHit()) {
        setFailed();
        return;
    }

    const auto pos = actor->getMtx().getTranslation();
    const auto displacement = pos - mStartPos;
    if (sead::Mathf::abs(displacement.dot(mLateralDir)) > mEscapeWidth) {
        const f32 distance =
            sead::Mathf::sqrt(ksys::util::sqXZDistance(act::getPlayerPosition(), pos));
        if (distance < *mContinueEscapeDistanceXZ_s)
            mEscapeWidth += *mAdditionalWidth_s;
        else
            setFinished();
        return;
    }

    if (displacement.y > mTargetHeight * *mStartReduceHeightRate_s && mTargetDir.y > 0.001f) {
        mTargetDir.y = approach(mTargetDir.y, 0.0f, 0.02f, 0.05f, 0.005f);
        mTargetDir.normalize();
    }

    bool easing = mEaseTakeoff;
    if (easing) {
        mTakeoffTimer.update();
        easing = actor->getASList()->getCurrentASName(0, 0) != "Fly";
    }
    // Both chases assume a nonzero interpolation interval. Until Fly starts, the ramp
    // also divides by the takeoff duration without checking for zero.
    f32 acceleration = mTargetSpeed / *mInterpolateFrameForMaxSpeed_s;
    if (easing) {
        const f32 progress = (mTakeoffDuration - mTakeoffTimer.value) / mTakeoffDuration;
        acceleration *= sead::Mathf::square(progress * 0.7f) + 0.1f;
    }
    mSpeed.chase(mTargetSpeed, acceleration);
    controller->setSpeed(mSpeed.value);
    mTurnSpeed.chase(*mTurnSpeed_s, *mTurnSpeed_s / *mInterpolateFrameForMaxSpeed_s);

    // The controller stores the requested direction separately from the speed. Only the
    // result of the turn is normalized, not this input.
    auto dir = controller->mVelocity;
    // The heading update queries the AS even though the same turn applies in both states.
    actor->getASList()->getCurrentASName(0, 0).isEqual("Fly");
    turnTowards(&dir, mTargetDir, mTurnSpeed.value);
    act::setCharacterControllerFrontDir(controller, dir);

    auto forward = actor->getMtx().getBase(2);
    auto horizontal = dir;
    horizontal.y = 0.0f;
    horizontal.normalize();
    if (actor->getASList()->getCurrentASName(0, 0) == "Fly") {
        turnTowards(&forward, horizontal, sead::Mathf::deg2rad(20.0f));
        mPitchLimit = approach(mPitchLimit, *mTargetUpperAngle_s, 0.05f, sead::Mathf::deg2rad(3.0f),
                               sead::Mathf::deg2rad(0.01f));
        turnTowards(&forward, dir, mPitchLimit);
        controller->updateVelocity(forward);
    } else {
        controller->updateVelocity(horizontal);
    }
}

}  // namespace uking::action
