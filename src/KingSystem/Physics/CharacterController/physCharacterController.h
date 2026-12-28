#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>

#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Physics/physDefines.h"

namespace ksys::phys {

class RigidBody;
class RigidBodyAccessor;
class CollisionInfo;
class ContactPointInfo;
class MaterialMask;

class CharacterController {
public:
    /// Returns the material mask of the controller's collision info.
    /// The body (0x7100f609cc) has not been decompiled yet; only its signature is known.
    const MaterialMask* getMaterialMask() const;
    /// Adds the controller's rigid body to the physics world.
    /// The body (0x7100f5ec30) has not been decompiled yet; only its signature is known.
    void addToWorld();
    /// Removes all of the controller's rigid bodies from the physics world.
    /// The body (0x7100f5ec44) has not been decompiled yet; only its signature is known.
    void removeFromWorld();
    /// Sets the contact of the controller's rigid body to none and notifies its contact helper.
    /// The body (0x7100f60604) has not been decompiled yet; only its signature is known.
    void setContactNone();
    /// Sets the contact of the controller's rigid body to all layers (0x7100f605f0).
    void setContactAll();
    /// Sets the controller's scale.
    /// The body (0x7100f5e95c) has not been decompiled yet; only its signature is known.
    void setScale(f32 scale);
    /// Sets the controller's rigid body fixed state and updates the controller's fixed flag.
    /// The body (0x7100f62bc0) has not been decompiled yet; only its signature is known.
    void setFixed(bool fixed);
    /// Sets the controller's jump flag and marks its state parameters as updated.
    /// The body (0x7100f5ef08) has not been decompiled yet; only its signature is known.
    void setJumping(bool enabled);
    /// Sets the jump height requested from the controller by the jump actions.
    void setJumpHeight(f32 height);
    /// Writes the vertical velocity needed for a jump of height @a jump_height under the
    /// controller's gravity to @a out as {0, speed, 0}.
    /// The body (0x7100f62640) has not been decompiled yet; only its signature is known.
    void calcJumpVelocity(sead::Vector3f* out, f32 jump_height);
    /// Sets the gravity factor applied to the controller's rigid body.
    /// The body (0x7100f5eeb8) has not been decompiled yet; only its signature is known.
    void setGravityFactor(f32 gravity_factor);

    /// Sets the gravity applied to the controller and its normalized direction.
    /// The body (0x7100f5ee1c) has not been decompiled yet; only its signature is known.
    void setGravity(const sead::Vector3f& gravity);

    /// Sets the maximum impulse the controller's rigid body accepts and refreshes the controller
    /// state that depends on it.
    /// The body (0x7100f62c14) has not been decompiled yet; only its signature is known.
    void setMaxImpulse(f32 max_impulse);
    /// Returns the maximum impulse the controller's rigid body accepts.
    /// The body (0x7100f62ca0) has not been decompiled yet; only its signature is known.
    f32 getMaxImpulse() const;
    /// Sets or clears the "ignore impulses" motion flag of the controller's rigid body and of its
    /// linked character bodies. Unlike the rigid body setter, @a clear is passed through as is.
    /// The body (0x7100f62ca8) has not been decompiled yet; only its signature is known.
    void clearIgnoreImpulses(bool clear);
    /// Sets or clears the "impulse accumulation disabled" flag of the controller's rigid body and
    /// of its linked character bodies. Unlike the rigid body setter, @a clear is passed through
    /// as is.
    /// The body (0x7100f5e764) has not been decompiled yet; only its signature is known.
    void clearImpulseAccumulationDisabled(bool clear);
    /// Sets or clears the "no collision response" flag of the controller's rigid body. @a clear
    /// is passed through as is.
    /// The body (0x7100f63554) has not been decompiled yet; only its signature is known.
    void clearNoCollisionResponse(bool clear);
    void enableContactLayer(ContactLayer);
    void disableContactLayer(ContactLayer);

    RigidBody* getRigidBody() const;
    /// Returns the controller body's accessor for reading the underlying physics velocities.
    /// The body (0x7100f635c4) has not been decompiled yet; only its signature is known.
    const RigidBodyAccessor& getRigidBodyAccessor() const;
    /// Returns the collision info of the controller's rigid body, or null if it has none.
    /// The body (0x7100f635f8) has not been decompiled yet; only its signature is known.
    CollisionInfo* getCollisionInfo() const;
    /// Writes the linear velocity of the controller's rigid body to @a out.
    /// The body (0x7100f5f598) has not been decompiled yet; only its signature is known.
    void getLinearVelocity(sead::Vector3f* out) const;
    /// Whether the controller's rigid body has been added to the physics world.
    bool isRigidBodyAddedToWorld() const;
    /// Removes all of the controller's rigid bodies from the physics world and resets their
    /// links. Returns whether every body was removed successfully.
    /// The body (0x7100f5ecc4) has not been decompiled yet; only its signature is known.
    bool removeRigidBodiesFromWorldAndResetLinks();
    /// Whether the controller's contact listener processed a contact.
    bool wasContactProcessed() const;
    ContactPointInfo* getContactPointInfo() const;
    /// Writes the position of the rigid body the controller currently uses to @a out. While the
    /// alternate rigid body requested with setRigidBodyState is active, its position is used.
    /// The body (0x7100f5f6e0) has not been decompiled yet; only its signature is known.
    void getCurrentRigidBodyPosition(sead::Vector3f* out) const;
    /// Writes the radius of the shape of the form at @a form_index to @a out and returns whether
    /// that form has a shape that exposes a usable radius (capsule, prism or sphere).
    /// The body (0x7100f62e74) has not been decompiled yet; only its signature is known.
    bool getFormRadius(f32* out, s32 form_index) const;
    /// Writes the form's vertex offset when it has a shape and a valid offset (0x7100f62efc).
    bool getFormVertexOffset(sead::Vector3f* out, s32 form_index) const;

    /// Returns the state of the controller's character context.
    s32 getState() const;

    /// Whether the controller's character context reports ground contact.
    bool isTouchingGround() const;

    /// Reads the cached ground hit flag, without testing for ground contact (0x7100f5f128).
    bool hasGroundHit() const;
    /// The listener caches the first qualifying steep contact on a ground layer.
    /// Only read its position and normal when hasGroundHit() is true.
    const sead::Vector3f& getGroundHitPosition() const;
    const sead::Vector3f& getGroundHitNormal() const;

    /// Writes the normal of the ground the controller is standing on to @a out.
    /// Returns false and leaves @a out untouched if no ground normal is available.
    /// The body (0x7100f5f234) has not been decompiled yet; only its signature is known.
    bool getGroundNormalMaybe(sead::Vector3f* out) const;

    /// Sets the movement speed forwarded to the controller's character states.
    /// The body (0x7100f5e7f0) has not been decompiled yet; only its signature is known.
    void setSpeed(f32 speed);

    /// Sets the speed scale applied to the controller's movement speed.
    /// The body (0x7100f5edd8) has not been decompiled yet; only its signature is known.
    void setSpeedScale(f32 scale);

    /// Sets the scale applied to the velocity requested with setRequestedVelocity().
    /// The body (0x7100f5ede0) has not been decompiled yet; only its signature is known.
    void setVelocityScale(f32 scale);

    /// Returns the speed previously set with setSpeed().
    /// The body (0x7100f5ef00) has not been decompiled yet; only its signature is known.
    f32 getSpeed() const;

    /// Sets the collision impulse scale of the controller's rigid body and of its linked
    /// character bodies.
    /// The body (0x7100f62dd0) has not been decompiled yet; only its signature is known.
    void setColImpulseScale(f32 scale);
    /// Returns the collision impulse scale of the controller's main rigid body (0x7100f62e5c).
    f32 getColImpulseScale() const;

    /// Computes the controller's velocity from @a velocity and applies it to the rigid body.
    /// The body (0x7100f5fdf0) has not been decompiled yet; only its signature is known.
    void updateVelocity(const sead::Vector3f& velocity);

    /// Computes the linear velocity the controller's rigid body needs in order to move to
    /// @a target_position and writes it to @a out.
    /// The body (0x7100f5fba8) has not been decompiled yet; only its signature is known.
    void computeLinearVelocity(sead::Vector3f* out, const sead::Vector3f& target_position) const;

    /// Adds @a impulse to the controller's accumulated impulse.
    /// The body (0x7100f60398) has not been decompiled yet; only its signature is known.
    void addImpulse(const sead::Vector3f& impulse);

    /// Sets the linear velocity of the controller's rigid body.
    /// The body (0x7100f5f6fc) has not been decompiled yet; only its signature is known.
    void setVelocity(const sead::Vector3f& velocity);

    /// Stores @a velocity in #mVelocity, the velocity the controller requests.
    /// The body (0x7100f5edbc) has not been decompiled yet; only its signature is known.
    void setRequestedVelocity(const sead::Vector3f& velocity);

    /// Sets the up direction of the controller's character proxy.
    /// The body (0x7100f5ede8) has not been decompiled yet; only its signature is known.
    void setUpDirection(const sead::Vector3f& up);
    /// Returns the up direction of the controller's character proxy.
    /// The body (0x7100f5ee08) has not been decompiled yet; only its signature is known.
    sead::Vector3f getUpDirection() const;

    /// Moves the controller to @a position by computing the linear velocity required to reach it.
    /// The body (0x7100f5fbe0) has not been decompiled yet; only its signature is known.
    void setPosition(const sead::Vector3f& position);

    /// Runs the controller's per-frame update: it refreshes the character context, queries the
    /// ground below the rigid body and reports the result as a bool.
    /// The body (0x7100f60e98) has not been decompiled yet; only its signature is known.
    bool update();

    /// Sets the angular velocity of the controller's rigid bodies.
    /// The body (0x7100f5fb24) has not been decompiled yet; only its signature is known.
    void setAngularVelocity(const sead::Vector3f& velocity);

    /// Computes the angular velocity for an orientation with the given up axis (0x7100f60088).
    /// The forward axis is derived from the requested velocity or the body's current heading.
    void computeAngularVelocityForUpDirection(sead::Vector3f* out, const sead::Vector3f& up,
                                              bool use_requested_velocity) const;

    /// Resets the state the movement and water code caches in the controller: the stored
    /// velocities, the water depth and the matching state flags. Used when the player respawns
    /// or when the controller is removed from the physics world.
    /// The body (0x7100f6059c) has not been decompiled yet; only its signature is known.
    void resetPlayerStateMaybe();

    /// Resets the controller's cached movement state: its velocity, gravity and motion flags.
    /// The body (0x7100f60ae0) has not been decompiled yet; only its signature is known.
    void resetMovementState();

    /// Writes the linear velocity of the controller's rigid body to @a out.
    /// The body (0x7100f5f598) has not been decompiled yet; only its signature is known.
    void getVelocity(sead::Vector3f* out) const;
    sead::Vector3f getVelocity() const {
        sead::Vector3f velocity;
        getVelocity(&velocity);
        return velocity;
    }

    /// Writes the angular velocity of the controller's rigid body to @a out.
    void getAngularVelocity(sead::Vector3f* out) const;
    sead::Vector3f getAngularVelocity() const {
        sead::Vector3f velocity;
        getAngularVelocity(&velocity);
        return velocity;
    }

    /// Writes the position of the controller's rigid body to @a out.
    void getPosition(sead::Vector3f* out) const;

    /// Mass of the controller's rigid body.
    float getMass() const;

    /// Sets the mass of the controller's rigid body.
    /// The body (0x7100f60368) has not been decompiled yet; only its signature is known.
    void setMass(f32 mass);

    /// Returns the velocity that gravity applied to the controller during its last update.
    /// A negative Y component means the character is falling.
    /// The body (0x7100f62b80) has not been decompiled yet; only its signature is known.
    const sead::Vector3f& getGravityVelocity() const;

    /// Whether the character controller allows climbing on water surfaces.
    bool isWaterClimbEnabled() const { return mFlags1.isOnBit(2); }

    /// Changes the controller's character state (motion type).
    /// The body (0x7100f5f458) has not been decompiled yet; only its signature is known.
    void setMotionType(ksys::act::MotionType motion_type);

    /// Switches the controller to the alternate rigid body used by the character state at
    /// @a index (or the current state when @a index is negative). When @a enabled is false the
    /// controller is switched back to its default rigid body.
    /// The body (0x7100f63388) has not been decompiled yet; only its signature is known.
    void setRigidBodyState(bool enabled, s32 index = -1);

    /// Changes the controller's active character form to the form at @a form_index and moves the
    /// current rigid body's transform to the body used by that form. The body (0x7100f5f270) has
    /// not been decompiled yet; only its signature is known.
    bool setForm(s32 form_index);

    /// Requests the standing form (form 0, 0x7100f62bb8).
    void setStandingForm();

    /// Enables or disables stepping up onto ledges.
    void setEnableStepUp(bool enabled);

    /// Sets the slope angle in degrees at which the character starts to slide (0x7100f5f07c).
    void setSlipAngleDeg(f32 angle);

    /// Limits the slopes the controller accepts to 45 degrees when @a use_45_degrees is set;
    /// otherwise the slope angle configured for the actor's form is restored.
    /// The body (0x7100f6321c) has not been decompiled yet; only its signature is known.
    void setMaxSlopeAngle45(bool use_45_degrees);

    /// Sets the controller's rigid body transform to @a mtx.
    /// The body (0x7100f60500) has not been decompiled yet; only its signature is known.
    void setMtxForWarp(const sead::Matrix34f& mtx);

    /// Computes the linear and angular velocity the controller's rigid body needs in order to
    /// reach @a mtx and applies it, so that the body moves there instead of being warped.
    /// The body (0x7100f5f938) has not been decompiled yet; only its signature is known.
    void setMtxForMove(const sead::Matrix34f& mtx);

    /// Computes the angular velocity the controller's rigid body needs so that its rotation
    /// matches @a mtx and applies it. Used after the actor has been warped into place, so only
    /// the rotation has to be applied.
    /// The body (0x7100f5fc8c) has not been decompiled yet; only its signature is known.
    void setMtxForRotation(const sead::Matrix34f& mtx);

    /// Sets the translation of the controller's rigid body transform to @a translation.
    /// The body (0x7100f605c8) has not been decompiled yet; only its signature is known.
    void setMtxTranslation(const sead::Vector3f& translation);

    /// Whether the character controller is resting on the ground.
    bool isOnGround();

private:
    // TODO: model/name the rest of the layout.
    u8 _0[0x64];  // 0x000

public:
    /// Requested velocity, in the controller's local space.
    /* 0x64 */ sead::Vector3f mVelocity{};

public:
    /// Gravity that is applied to the controller. Copied from ksys::phys::System.
    /* 0x70 */ sead::Vector3f mGravity;

public:
    /// The normalized direction of #mGravity.
    /* 0x7c */ sead::Vector3f mGravityDir{};

private:
    u8 _88[0x18];  // 0x088

public:
    /// Transform of the controller's rigid body.
    /* 0xa0 */ sead::Matrix34f mMtx = sead::Matrix34f::ident;
    const sead::Matrix34f& getMtx() const { return mMtx; }

    /// Writes the center of mass of the controller's rigid body, in local space, to @a out.
    void getRigidBodyCenterOfMassInLocal(sead::Vector3f* out) const;
    /// Sets the center of mass of the controller's rigid body, in local space (0x7100f62e64).
    void setRigidBodyCenterOfMassInLocal(const sead::Vector3f& center);
    /// Writes the transform of the controller's rigid body to @a out.
    void getRigidBodyTransform(sead::Matrix34f* out) const;

private:
    u8 _d0[0x104 - 0xd0];  // 0x0d0

public:
    /// Upper bound for the component of the rigid body's velocity along
    /// CharacterController::mGravityDir.
    /* 0x104 */ f32 mMaxSpeed{};

private:
    u8 _108[0x110 - 0x108];  // 0x108

public:
    /// Gravity factor applied to the controller's rigid body.
    /* 0x110 */ f32 mGravityFactor{};
    sead::BitFlag16 mFlags0;  // 0x114
    sead::BitFlag16 mFlags1;  // 0x116
    sead::BitFlag32 mFlags2;  // 0x118

public:
    /// Jump height requested from the controller by the jump actions.
    /* 0x11c */ f32 mJumpHeight{};

public:
    /// Velocity that gravity applied to the controller during its last update.
    /* 0x120 */ sead::Vector3f mGravityVelocity{};

private:
    u8 _12c[0x150 - 0x12c];  // 0x12c

public:
    /// Motion type; saved and cleared while the player climbs a waterfall.
    /* 0x150 */ u32 mMotionType;

private:
    u8 _154[0x180 - 0x154];  // 0x154

public:
    /// The controller's current movement velocity; used by the water actions to steer.
    /* 0x180 */ sead::Vector3f mMoveVelocity{};

    /// State used by the prey AI to detect a special motion state.
    /* 0x18c */ u8 mState;
    /* 0x18d */ u8 _18d[3];

private:
    u8 _190[0x210 - 0x190];  // 0x190

public:
    /// Depth of the water surrounding the character controller.
    /* 0x210 */ f32 mWaterDepth;

private:
    u8 _214[0x240 - 0x214];  // 0x214

public:
    /// Movement velocity requested through setCharacterControllerFrameVelocity.
    /* 0x240 */ sead::Vector3f mFrameVelocity{};
};

}  // namespace ksys::phys

/// Moves the character controller to @a pos and updates its transform.
/// The body (0x7100f60464) has not been decompiled yet; only its signature is known.
void warpActorToPosition(ksys::phys::CharacterController* controller, const sead::Vector3f& pos);
