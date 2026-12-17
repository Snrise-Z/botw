#pragma once

#include <container/seadPtrArray.h>
#include <gfx/seadColor.h>
#include <heap/seadDisposer.h>
#include <math/seadBoundBox.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Physics/RigidBody/physRigidBodyAccessor.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyContactEvent.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

enum hkpCollidableQualityType : int;
class hkQuaternionf;
class hkVector4f;
class hkpCollidable;
class hkpRigidBody;
class hkpShape;
class hkpMaxSizeMotion;
class hkpMotion;

namespace ksys::phys {

class CollisionInfo;
class ContactPointInfo;
class MotionAccessor;
struct RigidBodyInstanceParam;
class RigidBodyMotionEntity;
class RigidBodyMotionSensor;
class SystemGroupHandler;
class UserTag;

enum class ShouldFreeze : bool;
enum class PreserveVelocities : bool;
enum class PreserveMaxImpulse : bool;
enum class Fixed : bool;
enum class MarkLinearVelAsDirty : bool;
enum class PropagateToLinkedMotions : bool;
enum class KeepAngularVelocity : bool;
enum class TakeAngularVelocityIntoAccount : bool;

class RigidBase {
public:
    virtual ~RigidBase() = default;
};

struct RigidBodyCollisionMasks {
    /// See MaterialMaskData.
    u32 material_mask;
    /// EntityCollisionFilterInfo or ReceiverMask.
    u32 collision_filter_info;
    /// Contact layers we do not collide with.
    /// One bit per ContactLayer -- layers are relative to the layer base value.
    u32 ignored_layers;
};

class RigidBody : public sead::IDisposer, public RigidBase {
    SEAD_RTTI_BASE(RigidBody)
    friend class RigidBodyRequestMgr;

public:
    using CollisionMasks = RigidBodyCollisionMasks;

    enum class Type {
        FromShape = 0,
        Ragdoll = 1,
        FromResource = 2,
        TerrainHeightField = 3,
        StaticCompoundBody = 4,
        CharacterController = 5,
        TeraMesh = 6,
    };

    enum class Flag {
        IsSensor = 1 << 0,
        UpdateRequested = 1 << 1,
        /// Set after the body's linked motions and motion accessor registration have been reset
        /// (see RigidBody::removeFromWorld...AndResetLinks).
        LinksReset = 1 << 2,
        IsAddedToWorld = 1 << 3,
        /// Whether this body owns its shape. A body that owns its shape scales it when the body
        /// is rescaled and deletes it when the body is destroyed; a body whose shape is shared
        /// with another body does neither.
        OwnsShape = 1 << 4,
        /// Bodies that must not be pushed to the rigid body request manager (for example bodies
        /// created without a motion accessor). Cleared temporarily when a removal request has to
        /// be forced through.
        NoUpdateRequest = 1 << 5,
        /// Bodies that ignore all impulses.
        ImpulsesDisabled = 1 << 6,
        /// Indicates whether the Havok collidable has been configured to use a higher quality type.
        HighQualityCollidable = 1 << 7,
        UseSystemTimeFactor = 1 << 8,
        ExcludeFromRayCasts = 1 << 9,
        /// Set while gravity has been suspended for this body through the request manager
        /// (see RigidBody::requestSuspendGravity).
        GravitySuspended = 1 << 10,
        _800 = 1 << 11,
        _1000 = 1 << 12,
        /// Set once when the body touches water while standing on a terrain body.
        HasWaterTerrainContact = 1 << 13,
        /// Set once when the body touches a water volume.
        HasWaterVolumeContact = 1 << 14,
        /// Set once when the body touches a waterfall.
        HasWaterfallContact = 1 << 15,
        /// Set once when the body touches a water body.
        HasWaterContact = 1 << 16,
        FixedWithImpulsePreserved = 1 << 17,
        Fixed = 1 << 18,
        Frozen = 1 << 19,
        /// Whether the body ignores water (e.g. buoyancy and water contacts).
        IgnoreWater = 1 << 20,
        _200000 = 1 << 21,
        /// Inverse of the actor's "frozen by the stasis rune" state, propagated to its rigid
        /// bodies. Bodies with this flag set are excluded from EntityContactListener's ordinary
        /// object layers and therefore keep their contacts with the player and NPCs.
        IsNotStasised = 1 << 22,
        /// Whether the Havok body has constraints that have to be detached when it is removed
        /// from the world.
        HasConstraints = 1 << 23,
        /// Set on sensor bodies that are only used to detect overlaps, so the Havok body does not
        /// push colliding objects around.
        NoCollisionResponse = 1 << 24,
        /// Whether the Havok body is prevented from being deactivated (put to sleep).
        /// HasCollision and KeepActive also block deactivation, for other reasons.
        DeactivationDisabled = 1 << 25,
        /// Set while the body has at least one contact, so it is kept awake while it collides
        /// with something (see onCollisionAdded/onCollisionRemoved).
        HasCollision = 1 << 26,
        /// Set while the character controller driving this body requires the Havok body to stay
        /// active, so it is not deactivated (put to sleep).
        KeepActive = 1 << 27,
        NoCharStandingOn = 1 << 28,
        /// Motion type the body is scheduled to switch to (see
        /// RigidBody::updateMotionTypeRelatedFlags and
        /// RigidBody::triggerScheduledMotionTypeChange).
        ScheduledKeyframedMotion = 1 << 29,
        ScheduledFixedMotion = 1 << 30,
        ScheduledDynamicMotion = 1 << 31,
    };

    enum class MotionFlag {
        /// Whether somebody requested that the rigid body be added to the world.
        BodyAddRequested = 1 << 0,
        /// Whether somebody requested that the rigid body be removed from the world.
        BodyRemovalRequested = 1 << 1,
        Dynamic = 1 << 2,
        Keyframed = 1 << 3,
        Fixed = 1 << 4,
        DirtyTransform = 1 << 5,
        DirtyLinearVelocity = 1 << 6,
        DirtyAngularVelocity = 1 << 7,
        DirtyMaxVelOrTimeFactor = 1 << 8,
        DirtyMiscState = 1 << 9,
        DirtyMass = 1 << 10,
        DirtyCenterOfMassLocal = 1 << 11,
        DirtyInertiaLocal = 1 << 12,
        DirtyDampingOrGravityFactor = 1 << 13,
        DirtyShape = 1 << 14,
        /// The Havok collision filter has to be updated (see RigidBody::setCollisionFilterInfo).
        DirtyCollisionFilter = 1 << 15,
        /// Whether Havok deactivation has to be enabled or disabled based on the body's state
        /// (see RigidBody::updateDeactivation).
        DirtyDeactivation = 1 << 16,
        /// The Havok body has to be woken up before its updates are processed.
        ActivateRequested = 1 << 17,
        /// The position has to be re-synced after the motion object was replaced.
        DirtySweptTransform = 1 << 18,
        /// Whether the request manager's registration of this body's motion accessor has to be
        /// updated (see RigidBody::processUpdateRequests).
        MotionAccessorRegistrationDirty = 1 << 19,
    };

    enum class AlsoLockWorld : bool { Yes = true, No = false };

    class ScopedLock {
    public:
        explicit ScopedLock(RigidBody* body, AlsoLockWorld also_lock_world)
            : mBody(body), mAlsoLockWorld(also_lock_world) {
            mBody->lock(also_lock_world);
        }
        ~ScopedLock() { mBody->unlock(mAlsoLockWorld); }
        ScopedLock(const ScopedLock&) = delete;
        auto operator=(const ScopedLock&) = delete;

    private:
        RigidBody* mBody;
        AlsoLockWorld mAlsoLockWorld;
    };

    RigidBody(Type type, ContactLayerType layer_type, hkpRigidBody* hk_body,
              const sead::SafeString& name, sead::Heap* heap, bool owns_shape);
    ~RigidBody() override;

    virtual float getVolume();

    bool initMotionAccessorForDynamicMotion(sead::Heap* heap);
    bool initMotionAccessor(const RigidBodyInstanceParam& param, sead::Heap* heap,
                            bool init_motion);
    /// Create a hkpMotion in the specified motion storage and initialise it.
    bool createMotion(hkpMaxSizeMotion* motion, MotionType motion_type,
                      const RigidBodyInstanceParam& param);

    sead::SafeString getHkBodyName() const;
    hkpCollidable* getCollidable() const;

    void addToWorld();
    bool isActive() const;
    bool isAddedToWorld() const;
    bool isAddingBodyToWorld() const;
    bool isRemovingBodyFromWorld() const;
    void removeFromWorld();
    /// Returns true if the system has finished removing the body from the world and
    /// resetting body/accessor links, false otherwise.
    bool removeFromWorldAndResetLinks();

    /// Get the motion accessor if it is a RigidBodyMotionEntity. Returns nullptr otherwise.
    RigidBodyMotionEntity* getEntityMotionAccessor() const;
    /// Get the motion accessor if it is a RigidBodyMotionEntity. Returns nullptr otherwise.
    /// For internal use by the physics system.
    RigidBodyMotionEntity* getEntityMotionAccessorForSensor() const;

    /// Get the motion accessor if it is a RigidBodyMotionSensor. Returns nullptr otherwise.
    RigidBodyMotionSensor* getSensorMotionAccessor() const;
    /// Get the linked rigid body from the sensor motion accessor (or nullptr if there is none).
    RigidBody* getLinkedRigidBody() const;
    /// Reset the linked rigid body if we have a sensor motion accessor.
    void resetLinkedRigidBody() const;
    /// Set the linked rigid body. This can only be done for sensor rigid bodies.
    bool setLinkedRigidBody(RigidBody* body);
    bool isSensorLinkedBodyVelocitySyncDisabled() const;

    // 0x0000007100f8d840
    void removeFromWorldImmediately(void* arg = nullptr);

    MotionType getMotionType() const;

    void replaceMotionObject();
    // 0x0000007100f8e110
    void removeFromWorldImmediatelyAndResetLinks();
    // 0x0000007100f8e3fc
    void addToWorldImmediately(void* arg);

    CollisionInfo* getCollisionInfo() const { return mCollisionInfo; }
    void setCollisionInfo(CollisionInfo* info);

    ContactPointInfo* getContactPointInfo() const { return mContactPointInfo; }
    void setContactPointInfo(ContactPointInfo* info);

    bool getContactPoint(sead::Vector3f* pos_a, sead::Vector3f* pos_b,
                         sead::Vector3f* separating_normal, void* material_mask_a,
                         void* material_mask_b, RigidBody** other_body) const;

    void freeze(ShouldFreeze should_freeze, PreserveVelocities preserve_velocities,
                PreserveMaxImpulse preserve_max_impulse);
    void setFixedAndPreserveImpulse(Fixed fixed, MarkLinearVelAsDirty mark_linear_vel_as_dirty);
    void setFixed(Fixed fixed, PreserveVelocities preserve_velocities);
    void resetFrozenState();

    // 0x0000007100f8ee50 - FIXME: figure out what type is
    void requestSuspendGravity(u8 type);

    void updateCollidableQualityType(bool high_quality);

    void enableContactLayer(ContactLayer layer);
    void disableContactLayer(ContactLayer layer);
    void setContactMask(u32);
    void setContactAll();
    void setContactNone();
    sead::BitFlag32 getContactMask() const { return mContactMask; }
    sead::BitFlag32 getIgnoredLayers() const { return ~getContactMask(); }

    void enableGroundCollision(bool enabled);
    bool isGroundCollisionEnabled() const;

    void enableWaterCollision(bool enabled);
    bool isWaterCollisionEnabled() const;

    // region Collision filter info, receiver, group handler

    ContactLayer getContactLayer() const;
    ContactLayer getContactLayer(EntityCollisionMask info) const;
    /// Set a new contact layer. Its type must match the layer type of this rigid body.
    /// (Otherwise, this function does nothing.)
    void setContactLayer(ContactLayer layer);

    u32 getCollisionFilterInfo() const;
    void setCollisionFilterInfo(u32 info);

    auto getEntityCollisionFilterInfo() const {
        return EntityCollisionMask(getCollisionFilterInfo());
    }

    /// Only works for sensor rigid bodies that do not use a custom receiver.
    void setSensorReceiverIgnoredLayer(ContactLayer layer);
    /// Only works for sensor rigid bodies that do not use a custom receiver.
    void clearSensorReceiverIgnoredLayer();

    void setContactLayerAndHandler(ContactLayer layer, SystemGroupHandler* handler);
    void setContactLayerAndGroundHit(ContactLayer layer, GroundHit ground_hit);
    void setContactLayerAndGroundHitAndHandler(ContactLayer layer, GroundHit ground_hit,
                                               SystemGroupHandler* handler);

    void setSystemGroupHandler(SystemGroupHandler* handler);

    void setSensorCustomReceiver(const SensorCollisionMask& mask);
    void setSensorCustomReceiver(const SensorCollisionMask& mask,
                                 const SystemGroupHandler* handler);

    // endregion

    // region Ground hit

    /// Replace the current collision filter info with a ground hit mask.
    /// @param layer Contact layer (must be an entity layer; this function does nothing otherwise)
    /// @param mask  The new ground hit mask
    void setGroundHitMask(ContactLayer layer, u32 mask);

    /// Add a ground hit type to an existing ground hit mask.
    /// If this rigid body does not already have a ground hit mask or isn't an entity,
    /// then this function does nothing.
    void addGroundTypeToGroundHitMask(GroundHit ground_hit);

    /// Get the ground hit type for this rigid body.
    /// Only valid for entity rigid bodies that do *not* have a ground hit mask
    /// but a normal entity mask. Returns 0 if this is a sensor, HitAll if in ground hit mask mode.
    GroundHit getGroundHitType() const;

    /// Set a ground hit type. This can only be done for entity rigid bodies.
    void setGroundHitType(GroundHit ground_hit);

    // endregion

    void setColor(const sead::Color4f& color, const void* a, bool b);

    void setPosition(
        const sead::Vector3f& position,
        PropagateToLinkedMotions propagate_to_linked_motions = PropagateToLinkedMotions{true});
    void getPosition(sead::Vector3f* position) const;
    sead::Vector3f getPosition() const;
    virtual void onImpulse(RigidBody* body_b, float impulse) const;
    void getAabbInLocal(sead::BoundBox3f* aabb) const;
    void getAabbInWorld(sead::BoundBox3f* aabb) const;

    void getRotation(sead::Quatf* rotation) const;
    sead::Quatf getRotation() const;

    void getPositionAndRotation(sead::Vector3f* position, sead::Quatf* rotation) const;

    void getTransform(sead::Matrix34f* mtx) const;
    sead::Matrix34f getTransform() const;
    void setTransform(
        const sead::Matrix34f& mtx,
        PropagateToLinkedMotions propagate_to_linked_motions = PropagateToLinkedMotions{true});
    bool isTransformDirty() const;

    void updateShape();
    void setScale(float scale);

    void changeMotionType(MotionType motion_type);
    // 0x0000007100f9045c - calls a bunch of Havok world functions
    void doChangeMotionType(MotionType x, MotionType y);
    // 0x0000007100f908c8
    void processUpdateFlags();
    void updateMotionTypeRelatedFlags();
    void triggerScheduledMotionTypeChange();

    // region Velocity

    bool setLinearVelocity(const sead::Vector3f& velocity, float epsilon = sead::Mathf::epsilon());
    void getLinearVelocity(sead::Vector3f* velocity) const;
    sead::Vector3f getLinearVelocity() const;

    bool setAngularVelocity(const sead::Vector3f& velocity, float epsilon = sead::Mathf::epsilon());
    void getAngularVelocity(sead::Vector3f* velocity) const;
    sead::Vector3f getAngularVelocity() const;

    void getPointVelocity(sead::Vector3f* velocity, const sead::Vector3f& point) const;

    /// Move to the specified position and rotation by changing the linear and angular velocities.
    ///
    /// This is less expensive and less error prone than setTransform which may trigger a costly
    /// broadphase update and result in interpenetration.
    void changePositionAndRotation(const sead::Matrix34f& transform,
                                   float epsilon = sead::Mathf::epsilon());

    /// Modify the body's position by changing the linear velocity.
    /// This is preferable to setting the position directly (see changePositionAndRotation for an
    /// explanation).
    void changePosition(const sead::Vector3f& target_position,
                        KeepAngularVelocity keep_angular_velocity,
                        float epsilon = sead::Mathf::epsilon());

    /// Modify the body's rotation by changing the angular velocity.
    /// This is preferable to setting the rotation directly (see changePositionAndRotation for an
    /// explanation).
    void changeRotation(const sead::Quatf& target_rotation, float epsilon = sead::Mathf::epsilon());
    /// Modify the body's rotation by changing the angular velocity.
    /// This is preferable to setting the rotation directly (see changePositionAndRotation for an
    /// explanation).
    void changeRotation(const sead::Matrix34f& rotation_matrix,
                        float epsilon = sead::Mathf::epsilon());

    /// Compute the angular velocity that would be necessary to instantly reach the target rotation.
    void computeAngularVelocity(hkVector4f* velocity, const hkQuaternionf& target_rotation,
                                float inv_delta_time) const;
    /// Compute the angular velocity that would be necessary to instantly reach the target rotation.
    void computeAngularVelocity(hkVector4f* velocity, const sead::Quatf& target_rotation) const;
    /// Compute the angular velocity that would be necessary to instantly reach the target rotation.
    void computeAngularVelocity(sead::Vector3f* velocity, const sead::Quatf& target_rotation) const;
    /// Compute the angular velocity that would be necessary to instantly reach the target rotation.
    void computeAngularVelocity(sead::Vector3f* velocity,
                                const sead::Matrix34f& rotation_matrix) const;

    /// Compute the linear velocity that would be necessary to instantly reach the target position.
    void computeLinearVelocity(hkVector4f* velocity, const hkVector4f& target_position,
                               const hkQuaternionf& rotation, float inv_delta_time) const;
    /// Compute the linear velocity that would be necessary to instantly reach the target position.
    void computeLinearVelocity(hkVector4f* velocity, const hkVector4f& target_position,
                               TakeAngularVelocityIntoAccount take_angular_velocity_into_account,
                               float inv_delta_time) const;
    /// Compute the linear velocity that would be necessary to instantly reach the target position.
    void
    computeLinearVelocity(hkVector4f* velocity, const sead::Vector3f& target_position,
                          TakeAngularVelocityIntoAccount take_angular_velocity_into_account) const;
    /// Compute the linear velocity that would be necessary to instantly reach the target position.
    void
    computeLinearVelocity(sead::Vector3f* velocity, const sead::Vector3f& target_position,
                          TakeAngularVelocityIntoAccount take_angular_velocity_into_account) const;

    /// Compute the linear and angular velocities that would be necessary to instantly reach the
    /// target position and rotation.
    void computeVelocities(hkVector4f* linear_velocity, hkVector4f* angular_velocity,
                           const hkVector4f& position, const hkQuaternionf& rotation,
                           float inv_delta_time);
    /// Compute the linear and angular velocities that would be necessary to instantly reach the
    /// target position and rotation.
    void computeVelocities(hkVector4f* linear_velocity, hkVector4f* angular_velocity,
                           const hkVector4f& position, const hkQuaternionf& rotation);
    /// Compute the linear and angular velocities that would be necessary to instantly reach the
    /// target position and rotation.
    void computeVelocities(sead::Vector3f* linear_velocity, sead::Vector3f* angular_velocity,
                           const sead::Matrix34f& transform);

    float getInvDeltaTime() const;

    // endregion

    void setCenterOfMassInLocal(const sead::Vector3f& center);
    void getCenterOfMassInLocal(sead::Vector3f* center) const;
    sead::Vector3f getCenterOfMassInLocal() const;

    void getCenterOfMassInWorld(sead::Vector3f* center) const;
    sead::Vector3f getCenterOfMassInWorld() const;

    void setMaxLinearVelocity(float max);
    float getMaxLinearVelocity() const;

    void setMaxAngularVelocity(float max);
    float getMaxAngularVelocity() const;

    void applyLinearImpulse(const sead::Vector3f& impulse);
    void applyAngularImpulse(const sead::Vector3f& impulse);
    void applyPointImpulse(const sead::Vector3f& impulse, const sead::Vector3f& point);

    void setMass(float mass);
    float getMass() const;
    float getMassInv() const;

    void setInertiaLocal(const sead::Vector3f& inertia);
    void getInertiaLocal(sead::Vector3f* inertia) const;
    sead::Vector3f getInertiaLocal() const;

    /// Recalculate inertia, volume and center of mass based on the shape and mass of the rigid body
    /// and update this rigid body to match the computed values.
    virtual void resetInertiaAndCenterOfMass();

    /// All three parameters may be null.
    virtual void computeShapeVolumeMassProperties(float* volume, sead::Vector3f* center_of_mass,
                                                  sead::Vector3f* inertia_tensor);

    void setLinearDamping(float value);
    float getLinearDamping() const;

    void setAngularDamping(float value);
    float getAngularDamping() const;

    void setGravityFactor(float value);
    float getGravityFactor() const;

    virtual bool setTimeFactor(float value);
    float getTimeFactor() const;

    void setWaterBuoyancyScale(float scale);
    float getWaterBuoyancyScale() const;

    void setWaterFlowEffectiveRate(float rate);
    float getWaterFlowEffectiveRate() const;

    void setMagneMassScalingFactor(float factor);
    float getMagneMassScalingFactor() const;

    void setFrictionScale(float scale);
    float getFrictionScale() const;

    void setRestitutionScale(float scale);
    float getRestitutionScale() const;
    float getEffectiveRestitutionScale() const;

    void setMaxImpulse(float max);
    float getMaxImpulse() const;

    void setColImpulseScale(float scale);
    float getColImpulseScale() const;

    void clearIgnoreImpulses(bool clear);
    bool isIgnoreImpulsesOff() const;

    void setThrown(bool set);
    bool isThrown() const;

    void clearImpulseAccumulationDisabled(bool clear);
    bool isImpulseAccumulationDisabledOff() const;

    void clearIgnoreNormalForImpulse(bool clear);
    bool isIgnoreNormalForImpulseOff() const;

    void setMagneMassScalingTargetFlag(bool set);
    bool isMagneMassScalingTarget() const;

    bool isSensor() const { return mFlags.isOn(Flag::IsSensor); }
    bool isEntity() const { return !mFlags.isOn(Flag::IsSensor); }
    ContactLayerType getLayerType() const {
        return isSensor() ? ContactLayerType::Sensor : ContactLayerType::Entity;
    }

    bool hasFlag(Flag flag) const { return mFlags.isOn(flag); }
    const auto& getMotionFlags() const { return mMotionFlags; }
    void resetMotionFlagDirect(const MotionFlag flag) { mMotionFlags.reset(flag); }
    void setMotionFlag(MotionFlag flag);
    void setExcludeFromRayCasts() { mFlags.set(Flag::ExcludeFromRayCasts); }
    void resetExcludeFromRayCasts() { mFlags.reset(Flag::ExcludeFromRayCasts); }
    void setNoCollisionResponse() { mFlags.set(Flag::NoCollisionResponse); }
    void resetNoCollisionResponse() { mFlags.reset(Flag::NoCollisionResponse); }
    void setIgnoreWater(bool set) { mFlags.change(Flag::IgnoreWater, set); }

    hkpRigidBody* getHkBody() const { return mHkBody; }

    Type getType() const { return mType; }
    bool isCharacterControllerType() const { return mType == Type::CharacterController; }

    UserTag* getUserTag() const { return mUserTag; }
    void setUserTag(UserTag* tag) { mUserTag = tag; }

    bool hasConstraintWithUserData();
    // 0x0000007100f94e80
    bool isConstrainedToNonDynamicBody(int max_depth);
    // 0x0000007100f94f18
    bool isConstrainedToNonDynamicBodyImpl(RigidBody* origin, int depth, int max_depth);
    // 0x0000007100f950ac
    /// Returns whether one of the bodies this body is currently colliding with has the
    /// MagneMassScalingRemoved contact flag set on its motion accessor.
    bool hasCollidingBodyWithMagneMassScalingRemoved();

    void setImpulseRequested(bool set);
    bool isImpulseRequested() const;

    // 0x0000007100f955c0 - FIXME: types
    void processUpdateRequests(void* data = nullptr, void* data2 = nullptr);

    void clearDeactivationDisabled(bool clear);
    void clearHasCollision(bool clear);
    void clearKeepActive(bool clear);
    // 0x0000007100f95f8c
    void setMagneMassScalingTarget(bool set);

    void lock();
    void lock(AlsoLockWorld also_lock_world);
    void unlock();
    void unlock(AlsoLockWorld also_unlock_world);
    [[nodiscard]] auto makeScopedLock(AlsoLockWorld also_lock_world) {
        return ScopedLock(this, also_lock_world);
    }
    [[nodiscard]] auto makeScopedLock() { return makeScopedLock(AlsoLockWorld(isAddedToWorld())); }

    hkpMotion* getMotion() const;

    // 0x0000007100f96a4c
    void setRequestMgrContactCallbackEnabled(bool enabled);

    void setAlwaysCharacterMassScaling(bool set);
    bool isAlwaysCharacterMassScaling() const;

    void setNoGravity(bool set);
    bool isNoGravity() const;

    void setSmallMass(bool set);
    bool isSmallMass() const;

    // FIXME: return type
    virtual u32 getCollisionMasks(RigidBody::CollisionMasks* masks, const u32* shape_key,
                                  const sead::Vector3f& contact_point) = 0;

protected:
    /// Called whenever a shape update is requested.
    /// @return the new shape to use for the Havok rigid body or null to keep the current hkpShape
    virtual const hkpShape* getNewHavokShape_();

    /// The Havok shape used by the rigid body, or null if the body does not have one.
    virtual void* getHavokShape_();

    /// @return the new scale
    virtual float updateScale_(float scale, float old_scale);

public:
    /// Called when the rigid body goes beyond the broadphase border.
    ///
    /// Note: this is not guaranteed to be called if we have a user tag.
    /// The tag may choose not to invoke this callback.
    ///
    /// The default implementation just resets the position to the origin.
    virtual void onMaxPositionExceeded();

    /// Get the name of this rigid body or its user.
    virtual const char* getName();

    RigidBodyContactCallback* getContactCallback() const { return mContactCallback; }
    void setContactCallback(RigidBodyContactCallback* cb) { mContactCallback = cb; }

    RigidBodyAccessor& getRigidBodyAccessor() { return mRigidBodyAccessor; }
    const RigidBodyAccessor& getRigidBodyAccessor() const { return mRigidBodyAccessor; }

    // Internal.
    void setUseSystemTimeFactor(bool use) { mFlags.change(Flag::UseSystemTimeFactor, use); }
    // Internal.
    void clearNotStasised(bool clear) { mFlags.change(Flag::IsNotStasised, !clear); }
    // Internal.
    void setUpdateRequestedFlag() { mFlags.set(Flag::UpdateRequested); }
    // Internal.
    void setNoUpdateRequest() { mFlags.set(Flag::NoUpdateRequest); }
    // Internal.
    void setNoCharStandingOn(bool set) { mFlags.change(Flag::NoCharStandingOn, set); }

    // Internal.
    void onCollisionAdded() {
        if (mCollisionCount.increment() == 0)
            clearHasCollision(false);
    }

    // Internal.
    void onCollisionRemoved() {
        if (mCollisionCount.decrement() == 1)
            clearHasCollision(true);
    }

protected:
    void createMotionAccessor(sead::Heap* heap);
    void assertLayerType(ContactLayer layer) const;
    void onInvalidParameter(int code = 0);
    void notifyUserTag(int code);
    void updateDeactivation();
    void setCollidableQualityType(hkpCollidableQualityType quality);

    static int getLayerBit(int layer, ContactLayerType type) {
        // This is layer for Entity layers and layer - 0x20 for Sensor layers.
        // XXX: this should be using makeContactLayerMask.
        return layer - FirstSensor * int(type);
    }

    int getLayerBit(int layer) const { return getLayerBit(layer, getLayerType()); }

    sead::CriticalSection mCS;
    sead::TypedBitFlag<Flag, sead::Atomic<u32>> mFlags{};
    sead::TypedBitFlag<MotionFlag, sead::Atomic<u32>> mMotionFlags{};
    sead::BitFlag32 mContactMask{};
    hkpRigidBody* mHkBody;
    UserTag* mUserTag = nullptr;
    ContactPointInfo* mContactPointInfo = nullptr;
    CollisionInfo* mCollisionInfo = nullptr;
    u16 _98 = 0;
    RigidBodyAccessor mRigidBodyAccessor;
    f32 mScale = 1.0f;
    Type mType{};
    MotionAccessor* mMotionAccessor = nullptr;
    sead::Atomic<int> mCollisionCount;
    RigidBodyContactCallback* mContactCallback = nullptr;
};
KSYS_CHECK_SIZE_NX150(RigidBody, 0xD0);

/// Returns whether @a body is in contact with a rigid body that satisfies @a predicate and stores
/// that body in @a other_body. If @a predicate is null, every contact is accepted.
/// The body (0x7100eeb078) has not been decompiled yet; only its signature is known.
bool findCollidingBody(RigidBody* body, RigidBody** other_body,
                       sead::IDelegate2R<RigidBody*, RigidBody*, bool>* predicate);

}  // namespace ksys::phys
