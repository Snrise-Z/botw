#include "Game/Actor/actGuardianLeggedMoveController.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyAccessor.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

namespace {

/// Number of legs the controller supports at most. The leg positions of the Guardian's movement
/// state are only stored for this many legs.
constexpr s32 cMaxLegs = 6;

/// Speed at which the speed factor reaches 1.
constexpr f32 cSpeedForFullFactor = 10.0f;
/// Rate at which the speed factor approaches the requested speed.
constexpr f32 cSpeedFactorChaseUp = 0.01f;
/// Rate at which the speed factor approaches the requested speed when it is too high.
constexpr f32 cSpeedFactorChaseDown = 0.1f;
/// Step phase rates per frame, for a Guardian that is riding an impulse and one that is not.
constexpr f32 cImpulseStepPhaseRate = 0.08f;
constexpr f32 cStepsPerSecond = 30.0f;

/// Scale that converts a leg offset in the body's local plane to a world offset.
constexpr f32 cLegOffsetScale = 4.0f;
/// Distance at which a leg that is not attached to the body is spread out.
constexpr f32 cFootSpreadDistance = 8.5f;
/// Scale of the point impulse that pushes a leg that the Guardian asked to move.
constexpr f32 cImpulseLegScale = 3.0f;
/// Additional upward component of the point impulse that pushes a leg.
constexpr f32 cImpulseLegLift = 0.1f;
/// Scale of the point impulse that keeps the legs on the ground.
constexpr f32 cFootImpulseScale = 1.3f;
/// Scale of the point impulse that moves a single leg.
constexpr f32 cLegImpulseScale = 0.9f;
/// Scale of the angular impulse that rotates the body along with the movement direction.
constexpr f32 cLegAngularImpulseScale = -0.3f;
/// Scale of the angular impulse that keeps the body upright while every leg is on the ground.
constexpr f32 cUprightAngularImpulseScale = 2.5f;
/// Rate at which the angular velocity along the up direction of the body is damped.
constexpr f32 cAngularVelocityDamping = 0.1f;
/// Rates at which the stance factor is chased, for a Guardian that is close to its target and
/// one that is not.
constexpr f32 cStanceFactorChaseUp = 0.2f;
constexpr f32 cStanceFactorChaseDown = 0.02f;
/// Up component of a body below which the body counts as tilted.
constexpr f32 cTiltThreshold = 0.85f;
/// Stance timer value from which on the legs follow the legs' heights.
constexpr f32 cStanceTimerThreshold = 30.0f;
/// Maximum value of the stance timer.
constexpr f32 cStanceTimerLimit = 150.0f;
/// Clamp of the normalized leg heights.
constexpr f32 cLegHeightClamp = 0.1f;
/// Clamp of the foot direction components.
constexpr f32 cSlopeClamp = 0.1f;
/// Rate at which the lift of a leg is chased.
constexpr f32 cLegLiftChaseRate = 0.01f;

/// Coefficients of the low-pass filters that smooth the leg heights and the leg velocities.
constexpr f32 cLegHeightCoefA = 6.0f;
constexpr f32 cLegHeightCoefB = 0.0f;
constexpr f32 cLegHeightCoefC = 2.0f;
constexpr f32 cLegVelocityCoefA = 0.03f;
constexpr f32 cLegVelocityCoefB = 0.0f;
constexpr f32 cLegVelocityCoefC = 0.4f;
/// Coefficients of the low-pass filters that smooth the offset and the velocity of the body.
constexpr f32 cBodyOffsetCoefA = 12.0f;
constexpr f32 cBodyOffsetCoefB = 0.0f;
constexpr f32 cBodyOffsetCoefC = 20.0f;
constexpr f32 cBodyVelocityCoefA = 0.18f;
constexpr f32 cBodyVelocityCoefB = 0.0f;
constexpr f32 cBodyVelocityCoefC = 0.12f;

/// Updates the filter that smooths @a smoother towards the target value it holds.
void updateValueSmoother(GuardianLeggedMoveController::ValueSmoother* smoother, f32 dt) {
    const f32 delta = smoother->mTarget - smoother->mValue;
    smoother->mAverage = dt * delta + smoother->mAverage * 0.5f;
    smoother->mDerivative = (delta - smoother->mDelta) / dt;
    smoother->mDelta = delta;
    smoother->mOut =
        delta * smoother->mCoefA + smoother->mAverage * smoother->mCoefC + delta * smoother->mCoefB;
}

/// Updates the filter that smooths the offset of the body with @a value.
void updateBodyOffsetSmoother(GuardianLeggedMoveController::Vec3Smoother* smoother,
                              const sead::Vector3f& value, f32 dt) {
    const sead::Vector3f delta = value - smoother->mPrev;
    smoother->mAverage = value * dt + smoother->mAverage * 0.5f;
    smoother->mDerivative = delta / dt;
    smoother->mPrev = value;
    smoother->mOut =
        value * smoother->mCoefA + smoother->mAverage * smoother->mCoefC + value * smoother->mCoefB;
}

/// Updates the filter that smooths the velocity of the body towards @a target.
void updateBodyVelocitySmoother(GuardianLeggedMoveController::Vec3Smoother* smoother,
                                const sead::Vector3f& target, f32 dt) {
    const sead::Vector3f delta = target - smoother->mOffset;
    smoother->mAverage = delta * dt + smoother->mAverage * 0.5f;
    smoother->mDerivative = (delta - smoother->mPrev) / dt;
    smoother->mPrev = delta;
    smoother->mOut =
        delta * smoother->mCoefA + smoother->mAverage * smoother->mCoefC + delta * smoother->mCoefB;
}

}  // namespace

// NON_MATCHING: codegen only. The tilt threshold and the stance factor chase rates are loaded
// from memory in the original, while they are compile-time constants here, and the branches of
// the stance factor chase are laid out differently. The stance timer, the stance factor and the
// flag bits are the same.
void GuardianLeggedMoveController::updateStance(Guardian::MoveCtl* move) {
    if (isTargetClose())
        sead::Mathf::chase(&mStanceFactor, 1.0f,
                           ksys::VFR::instance()->getDeltaFrame() * cStanceFactorChaseUp);
    else
        sead::Mathf::chase(&mStanceFactor, 0.0f,
                           ksys::VFR::instance()->getDeltaFrame() * cStanceFactorChaseDown);

    if (move->mBodyUp.y < cTiltThreshold) {
        ksys::Timer::update(&mStanceTimer, 1.0f);
        if (mStanceTimer > cStanceTimerLimit) {
            mStanceTimer = cStanceTimerLimit;
            if (!mFlags.isOn(Flag::LongStance))
                mFlags.set(Flag::LongStance);
            mFlags.set(Flag::IsTilted);
        } else {
            mFlags.set(Flag::IsTilted);
        }
    } else {
        ksys::Timer::update(&mStanceTimer, -10.0f);
        if (mStanceTimer < 0.0f) {
            mStanceTimer = 0.0f;
            if (mFlags.isOn(Flag::LongStance))
                mFlags.reset(Flag::LongStance);
            mFlags.reset(Flag::IsTilted);
        } else {
            mFlags.reset(Flag::IsTilted);
        }
    }
}

// NON_MATCHING: codegen only. The original reads its tuning values from the movement parameter
// table of the Guardian, which is mapped as compile-time constants here, so the loads become
// immediates and the register allocation and instruction scheduling differ. The impulses, the
// movement parameters handed to updateLegs and the controller state are the same.
void GuardianLeggedMoveController::applyMove(Guardian::MoveCtl* move) {
    auto* body = getOwnerActorRigidBody();
    if (!body)
        return;

    updateStance(move);

    // While the Guardian stands still, the legs keep the direction that the actions saved last.
    if (mFlags.isOn(Flag::LongStance) || isTargetClose()) {
        mMoveDir = move->mSavedRightDir;
        mMoveDir.y = 0.0f;
        if (mMoveDir.normalize() <= 0.0f)
            mMoveDir = sead::Vector3f::ez;
    }

    const f32 desired_speed = move->mDist;
    // The vertical velocity of the body does not count towards its speed.
    sead::Vector3f linear_vel = getOwnerActorRigidBody()->getLinearVelocity();
    linear_vel.y = 0.0f;
    const f32 current_speed = linear_vel.length();

    // Chase the speed factor towards the speed the move direction calculator asked for.
    const f32 target_speed_factor =
        sead::Mathf::clamp(desired_speed / cSpeedForFullFactor, 0.0f, 1.0f);
    const f32 delta_frame = ksys::VFR::instance()->getDeltaFrame();
    sead::Mathf::chase(&mSpeedFactor, target_speed_factor,
                       delta_frame * (target_speed_factor > mSpeedFactor ? cSpeedFactorChaseUp :
                                                                           cSpeedFactorChaseDown));

    if (move->mDebugFlags & 1) {
        sead::FormatFixedSafeString<64> text("Desired Speed : %f", desired_speed);
    }
    if (move->mDebugFlags & 1) {
        sead::FormatFixedSafeString<64> text(
            "\nCurrent Speed : %f",
            move->mGuardian->mControllerFlags.isOn(Guardian::ControllerFlag::DisableImpulses) ?
                0.0f :
                current_speed);
    }
    if (move->mDebugFlags & 1) {
        sead::FormatFixedSafeString<64> text("\n\nSpeed  Factor : %f", mSpeedFactor);
    }

    // Interpolate the movement parameters with the speed factor.
    MoveParam param;
    param.mSpeedFactor = mSpeedFactor;
    param.mStepCycleDuration = sead::lerp(3.0f, 1.5f, mSpeedFactor);
    param.mStepPhaseRate = sead::lerp(0.18f, 0.12f, mSpeedFactor);
    param.mStepWidth = sead::lerp(5.0f, 6.0f, mSpeedFactor);
    param.mStepHeight = sead::lerp(1.5f, 1.5f, mSpeedFactor);
    param.mStepLength = sead::lerp(2.5f, 4.0f, mSpeedFactor);
    param.mLegSpread = sead::lerp(8.0f, 8.0f, mSpeedFactor);
    param.mLegScale = sead::lerp(1.8f, 1.8f, mSpeedFactor);
    param.mLegRadius = sead::lerp(0.2f, 0.2f, mSpeedFactor);
    param.mFootReach = sead::lerp(2.0f, 2.0f, mSpeedFactor);
    param.mFootHeight = sead::lerp(0.2f, 0.2f, mSpeedFactor);
    param.mFlags = mFlags.getDirect();

    if (move->mGuardian->mControllerFlags.isOn(Guardian::ControllerFlag::DisableImpulses))
        param.mStepPhaseRate = cImpulseStepPhaseRate;

    mFlags.reset(Flag::ResetRequested);
    move->mStepValue = param.mStepPhaseRate * cStepsPerSecond / param.mStepCycleDuration;

    // Build the axes that the offsets of the legs are projected onto.
    const sead::Vector3f up = sead::Vector3f::ey;
    sead::Vector3f tilt_dir = up.cross(move->mTiltDir);
    tilt_dir.normalize();
    sead::Vector3f slope_dir = tilt_dir.cross(up);
    slope_dir.normalize();

    const f32 stance_factor = mStanceFactor;
    const u32 prev_grounded_mask = mPrevGroundedLegMask;

    // Project the offsets of the legs onto the axes to find out how far the body has to be
    // tilted, lifted and shifted to reach them.
    move->mGroundedLegMask = 0;
    s32 num_grounded = 0;
    f32 min_tilt = 0.0f;
    f32 max_tilt = 0.0f;
    f32 min_up = 0.0f;
    f32 max_up = 0.0f;
    f32 min_slope = 0.0f;
    f32 max_slope = 0.0f;

    if (move->mNumLegs >= 1) {
        min_tilt = sead::Mathf::maxNumber();
        max_tilt = sead::Mathf::minNumber();
        min_up = sead::Mathf::maxNumber();
        max_up = param.mLegScale;
        min_slope = sead::Mathf::maxNumber();
        max_slope = sead::Mathf::minNumber();

        f32 leg_scale = param.mLegScale;
        f32 leg_radius = param.mLegRadius;

        for (s32 i = 0; i < move->mNumLegs; ++i) {
            const s32 idx = i < cMaxLegs ? i : 0;
            sead::Vector3f& leg_pos = move->mLegPos[idx];
            auto* leg = mLegs[i];

            bool grounded = false;
            if (move->mGuardian->isLegAttached(i)) {
                leg->mBody->transformVertices(&leg_pos, &move->mLegPos2[idx]);
                grounded = true;
            }

            if ((leg->mFlags & 0x400) == 0) {
                leg_scale = 1.8f;
                leg_radius = 1.8f;
            }

            sead::Vector3f offset;
            if (grounded) {
                move->mGroundedLegMask |= 1u << i;
                offset = leg_pos - move->mBodyPos;
                ++num_grounded;
            } else {
                const sead::Vector2f& leg_offset = move->mGuardian->getLegOffset(i);
                offset.set(leg_offset.x * cLegOffsetScale, 0.0f, leg_offset.y * cLegOffsetScale);
                offset.rotate(move->mBodyMtx);
                offset.normalize();
                offset *= cFootSpreadDistance;
            }

            f32 projection = tilt_dir.dot(offset);
            min_tilt = sead::Mathf::min(min_tilt, projection);
            max_tilt = sead::Mathf::max(max_tilt, projection);

            projection = up.dot(offset);
            min_up = sead::Mathf::min(min_up, projection);
            max_up = sead::Mathf::max(max_up, projection);

            projection = slope_dir.dot(offset);
            min_slope = sead::Mathf::min(min_slope, projection);
            max_slope = sead::Mathf::max(max_slope, projection);
        }

        param.mLegScale = leg_scale;
        param.mLegRadius = leg_radius;

        if (num_grounded == 0) {
            min_tilt = 0.0f;
            max_tilt = 0.0f;
            min_up = 0.0f;
            max_up = 0.0f;
            min_slope = 0.0f;
            max_slope = 0.0f;
        } else if (num_grounded >= 2 && mFlags.isOnAll(Flag::LongStance | Flag::IsTilted)) {
            // Every leg is on the ground and the stance has settled: rotate the body so that it
            // stays upright.
            sead::Vector3f dir = move->mBodyUp.cross(up);
            dir.normalize();
            dir *= cUprightAngularImpulseScale;
            body->applyAngularImpulse(dir * body->getMass());
        }
    }

    if (move->mNumLegs >= 1) {
        // Update which legs just touched the ground and which ones just left it.
        u32 airborne_mask = move->mAirborneLegMask;
        for (s32 i = 0; i < move->mNumLegs; ++i) {
            const u32 bit = 1u << i;
            if ((prev_grounded_mask & bit) == 0) {
                if ((move->mGroundedLegMask & bit) != 0)
                    move->mGroundContactMask |= bit;
                else
                    move->mGroundContactMask &= ~bit;
                airborne_mask &= ~bit;
            } else {
                move->mGroundContactMask &= ~bit;
                if ((move->mGroundedLegMask & bit) != 0)
                    airborne_mask &= ~bit;
                else
                    airborne_mask |= bit;
            }
        }
        move->mAirborneLegMask = airborne_mask;
    }

    mLastPos.set(0.0f, 0.0f, 0.0f);
    move->mHasContact = false;
    sead::Vector3f contact_pos = sead::Vector3f::zero;

    if (auto* info = mBody->getContactPointInfo()) {
        if (info->getNumContactPoints() != 0 && info->begin() != info->end()) {
            info->begin().getPointPosition(&contact_pos,
                                           ksys::phys::ContactPointInfo::Iterator::Point::BodyB);
            move->mHasContact = true;
        }
        mBody->changePosition(move->mBodyPos, ksys::phys::KeepAngularVelocity{false},
                              sead::Mathf::epsilon());
    }

    // Push the leg that the Guardian marked so that it reaches the ground faster.
    const s8 impulse_leg = move->mGuardian->mImpulseLegIndex;
    if (move->mGuardian->mControllerFlags.isOn(Guardian::ControllerFlag::DisableImpulses) &&
        impulse_leg >= 0 && impulse_leg < move->mNumLegs) {
        const sead::Vector2f& leg_offset = move->mGuardian->getLegOffset(impulse_leg);
        sead::Vector3f target(leg_offset.x * cLegOffsetScale, 0.0f, leg_offset.y * cLegOffsetScale);
        target.rotate(move->mBodyMtx);
        target += move->mBodyPos;

        const s32 idx = impulse_leg < cMaxLegs ? impulse_leg : 0;
        sead::Vector3f dir = move->mLegPos[idx] - target;
        const f32 dist = dir.normalize();
        dir.normalize();
        dir.y += cImpulseLegLift;

        const sead::Vector3f impulse =
            dir * body->getMass() * dist * move->mDeltaTime * cImpulseLegScale;
        body->applyPointImpulse(impulse, target);
    }

    // Factor that scales the impulses that keep the body upright and that rotate it along with
    // the movement direction. It is zero while no leg is on the ground.
    f32 contact_factor = 0.0f;
    if (num_grounded != 0 && move->mNumLegs >= 1) {
        contact_factor = sead::Mathf::clampMax(
            (static_cast<f32>(num_grounded) + 1.0f) / static_cast<f32>(move->mNumLegs), 1.0f);
    }

    if (move->mHasContact && isStateBitSet() && !isTargetClose()) {
        // Reconstruct the offset of the body from the offsets of the legs and smooth it.
        mBodyOffset.mOffset.set(0.0f, 0.0f, 0.0f);
        sead::Vector3f offset(0.0f, 0.0f, 0.0f);
        if (move->mStanceTimer > cStanceTimerThreshold && mMoveDirCalc != nullptr) {
            offset = up * ((min_up + max_up) * 0.5f) + tilt_dir * ((min_tilt + max_tilt) * 0.5f) +
                     slope_dir * ((min_slope + max_slope) * 0.5f);
        }
        mBodyOffset.mValue = offset;
        mBodyOffset.mCoefA = cBodyOffsetCoefA;
        mBodyOffset.mCoefB = cBodyOffsetCoefB;
        mBodyOffset.mCoefC = cBodyOffsetCoefC;
        updateBodyOffsetSmoother(&mBodyOffset, offset, move->mDeltaTime);

        // Smooth the velocity of the body towards the velocity the actions asked for.
        body->getRigidBodyAccessor().getLinearVelocity(&mBodyVelocity.mOffset);
        mBodyVelocity.mValue = move->mDir2 * move->mDist;
        if (mBodyVelocity.mValue.isNan())
            mBodyVelocity.mValue.set(0.0f, 0.0f, 0.0f);
        if (mBodyVelocity.mOffset.isNan())
            mBodyVelocity.mOffset.set(0.0f, 0.0f, 0.0f);
        mBodyVelocity.mCoefA = cBodyVelocityCoefA;
        mBodyVelocity.mCoefB = cBodyVelocityCoefB;
        mBodyVelocity.mCoefC = cBodyVelocityCoefC;
        updateBodyVelocitySmoother(&mBodyVelocity, mBodyVelocity.mValue, move->mDeltaTime);

        // Push the body towards its target velocity, but only along the ground.
        if (!move->mGuardian->mControllerFlags.isOn(Guardian::ControllerFlag::DisableImpulses)) {
            const f32 stance = 1.0f - stance_factor;
            const sead::Vector3f dir =
                mBodyVelocity.mOut * cFootImpulseScale * contact_factor * stance * stance;
            const sead::Vector3f body_up = move->mBodyUp;
            const sead::Vector3f impulse = (dir - body_up * body_up.dot(dir)) * body->getMass();
            body->applyLinearImpulse(impulse);
        }

        // Update the legs that the Guardian can currently move.
        const s32 num_legs = mLegHeightSmoothers.mCount;
        for (s32 i = 0; i < num_legs; ++i) {
            if (!move->mGuardian->isLegAttached(i))
                continue;
            if ((move->mGroundedLegMask & (1u << i)) == 0)
                continue;

            auto* leg = mLegs[i];
            if (leg->mFlags & 0x80)
                continue;

            const s32 idx = i < cMaxLegs ? i : 0;
            const sead::Vector2f& leg_offset = move->mGuardian->getLegOffset(i);
            sead::Vector3f local(leg_offset.x * cLegOffsetScale, 0.0f,
                                 leg_offset.y * cLegOffsetScale);
            local.rotate(move->mBodyMtx);
            const sead::Vector3f target = move->mBodyPos + local;

            // Direction from the body towards the leg, flattened onto the ground.
            sead::Vector3f dir = local;
            dir.y = 0.0f;
            dir.normalize();

            // How far the leg is from the ground, and how the slope the body is standing on
            // affects that distance.
            const f32 leg_height = (move->mLegPos[idx].y - contact_pos.y) / cFootSpreadDistance;
            const f32 slope = sead::Mathf::clamp(move->mFootDir.y, -cSlopeClamp, cSlopeClamp);
            const f32 lift_target =
                (leg_height - sead::Mathf::clamp(leg_height, -cLegHeightClamp, cLegHeightClamp)) +
                dir.dot(move->mFootDir) * slope;

            sead::Mathf::chase(mLegLiftSmoothers[i], lift_target,
                               cLegLiftChaseRate * ksys::VFR::instance()->getDeltaFrame());
            const f32 lift = cLegOffsetScale * (dir.y + *mLegLiftSmoothers[i]);

            auto* height_smoother = mLegHeightSmoothers[i];
            height_smoother->mValue = target.y;
            height_smoother->mTarget = move->mFootOffset.y + (contact_pos.y + lift);
            height_smoother->mCoefA = cLegHeightCoefA;
            height_smoother->mCoefB = cLegHeightCoefB;
            height_smoother->mCoefC = cLegHeightCoefC;
            updateValueSmoother(height_smoother, move->mDeltaTime);

            sead::Vector3f point_velocity;
            body->getRigidBodyAccessor().getPointVelocity(&point_velocity, target);

            auto* velocity_smoother = mLegVelocitySmoothers[i];
            velocity_smoother->mValue = point_velocity.y;
            velocity_smoother->mTarget = height_smoother->mOut;
            velocity_smoother->mCoefA = cLegVelocityCoefA;
            velocity_smoother->mCoefB = cLegVelocityCoefB;
            velocity_smoother->mCoefC = cLegVelocityCoefC;
            updateValueSmoother(velocity_smoother, move->mDeltaTime);

            const bool grounded_contact =
                move->mHasContact && isStateBitSet() && (leg->mFlags & 0x30) != 0;
            if (!grounded_contact &&
                move->mGuardian->mControllerFlags.isOn(
                    Guardian::ControllerFlag::RequireGroundContactForLegImpulse))
                continue;

            if (!move->mGuardian->mControllerFlags.isOn(
                    Guardian::ControllerFlag::DisableImpulses)) {
                const f32 blend = 1.0f - leg->mBlend;
                const f32 scale =
                    velocity_smoother->mOut * cLegImpulseScale * blend * blend * move->mFrameRate;
                body->applyPointImpulse(sead::Vector3f::ey * scale * body->getMass(), target);
            }
        }
    }

    // Pick the direction in which the legs are spread out the most.
    s32 dir_index = 0;
    const s32 num_dirs = mLegHeightSmoothers.mCount;
    if (num_dirs >= 1) {
        f32 best = -1.0f;
        for (s32 i = 0; i < num_dirs; ++i) {
            sead::Vector3f dir;
            calcXZDirFromCircleDivision(&dir, i, num_dirs);
            rotateVec3XZByAngleXTowardZ(&dir, sead::Mathf::pi() / static_cast<f32>(move->mNumLegs));
            const f32 dot = dir.dot(move->mSlopeDir);
            if (best < dot) {
                best = dot;
                dir_index = i;
            }
        }
    }

    mPrevGroundedLegMask = move->mGroundedLegMask;

    // Damp the part of the angular velocity that rotates the body around its up direction.
    sead::Vector3f angular_velocity;
    getOwnerActorRigidBody()->getAngularVelocity(&angular_velocity);
    const sead::Vector3f body_up = move->mBodyUp;
    const f32 up_velocity = body_up.dot(angular_velocity);
    angular_velocity -= body_up * up_velocity * cAngularVelocityDamping * contact_factor;
    getOwnerActorRigidBody()->setAngularVelocity(angular_velocity, sead::Mathf::epsilon());

    // Rotate the body along with the direction the Guardian is moving in.
    sead::Vector3f theta = body_up.cross(mMoveDir);
    theta.normalize();
    const f32 torque_scale = move->mFrameRate * cLegAngularImpulseScale *
                             getOwnerActorRigidBody()->getMass() * contact_factor;
    const sead::Vector3f torque = theta.cross(move->mBodyRight) * torque_scale;
    if (!move->mGuardian->mControllerFlags.isOn(Guardian::ControllerFlag::DisableImpulses))
        getOwnerActorRigidBody()->applyAngularImpulse(torque);

    updateLegs(move, &param, dir_index);
}

}  // namespace uking::act
