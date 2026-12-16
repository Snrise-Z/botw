#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Physics/RigidBody/physMotionAccessor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

class hkpMaxSizeMotion;
class hkpMotion;

namespace ksys::phys {

class RigidBodyMotionSensor;

class RigidBodyMotionEntity : public MotionAccessor {
    SEAD_RTTI_OVERRIDE(RigidBodyMotionEntity, MotionAccessor)
    friend class RigidBody;

public:
    enum class Flag {
        AlwaysCharacterMassScaling = 1 << 0,
        /// Set while this body's motion accessor is registered with the rigid body request
        /// manager (RigidBodyRequestMgr::registerMotionAccessor). Only accessors that have at
        /// least one linked sensor accessor are tracked by the manager.
        RegisteredWithRequestMgr = 1 << 1,
        /// Set while the body's collision impulses must not feed EntityContactListener's impulse
        /// entry system. Set by the carrying/putting code (CarriedData, PutFromParent), by
        /// PlayerActionClimb and by the IceMaker/korok pot AI while the body is being
        /// manipulated, so it is not knocked around (see
        /// EntityContactListener::shouldAddImpulseEntry).
        IgnoreImpulses = 1 << 2,
        /// Set while the body has been thrown (startThrownPhysics / stopThrownPhysics). Thrown
        /// bodies always get an impulse entry regardless of their max impulse.
        Thrown = 1 << 3,
        /// Set on heavy/climbing bodies (giant enemies, PlayerClimbPhysics, SwitchHit). When set
        /// ContactMgr uses only the body's own impulse instead of summing the two bodies'
        /// impulses (see ContactMgr::processImpulseEntry).
        ImpulseAccumulationDisabled = 1 << 4,
        /// Set from RigidBodyInstanceParam::ignore_normal_for_impulse. When set, ContactMgr
        /// uses the length of the relative velocity for the impulse instead of projecting it onto
        /// the contact normal; only while it is unset does it project onto the contact normal.
        IgnoreNormalForImpulse = 1 << 5,
        /// Set when the actor sends the impulse message (Actor::doHandleMessage_) and cleared by
        /// ContactMgr::processImpulseEntry once the impulse has been handled. EntityContactListener
        /// only creates impulse entries for bodies with this bit set.
        ImpulseRequested = 1 << 6,
        /// Set on bodies that participate in magne mass scaling; EntityContactListener checks it
        /// before applying the scaling to a contact and keeps the scaling flags when it is set.
        MagneMassScalingTarget = 1 << 7,
        /// Set when the body is reconfigured as a gravity-free dynamic body (giant bodies and
        /// loose child bodies); their gravity factor is also set to zero.
        NoGravity = 1 << 8,
        /// Set on rigid bodies that belong to actors carrying the StopTimerSmallMass tag.
        /// Freezing a body with this flag uses a much smaller mass scaling factor (see freeze).
        SmallMass = 1 << 9,
    };

    /// Tracks the state of the magne mass scaling (see physEntityContactListener) applied to the
    /// contacts this body is involved in, so that it can be re-established or cleaned up at the
    /// end of a simulation step.
    enum class ContactFlag {
        /// Set while magne mass scaling is applied to one of this body's contacts.
        MagneMassScalingActive = 1 << 0,
        /// Set when the contact that carried the magne mass scaling is removed.
        MagneMassScalingRemoved = 1 << 1,
        /// Set while the magne mass scaling is re-applied at the end of a step.
        MagneMassScalingReactivated = 1 << 2,
    };

    explicit RigidBodyMotionEntity(RigidBody* body);

    void setTransform(const sead::Matrix34f& mtx, bool propagate_to_linked_motions) override;
    void setPosition(const sead::Vector3f& position, bool propagate_to_linked_motions) override;
    void getPosition(sead::Vector3f* position) override;
    hkVector4f getPosition() const;
    void getRotation(sead::Quatf* rotation) override;
    hkQuaternionf getRotation() const;
    void getTransform(sead::Matrix34f* mtx) override;

    void setCenterOfMassInLocal(const sead::Vector3f& center) override;
    void getCenterOfMassInLocal(sead::Vector3f* center) override;

    bool setLinearVelocity(const sead::Vector3f& velocity, float epsilon) override;
    bool setLinearVelocity(const hkVector4f& velocity, float epsilon) override;
    void getLinearVelocity(sead::Vector3f* velocity) override;
    bool setAngularVelocity(const sead::Vector3f& velocity, float epsilon) override;
    bool setAngularVelocity(const hkVector4f& velocity, float epsilon) override;
    void getAngularVelocity(sead::Vector3f* velocity) override;

    void setMaxLinearVelocity(float max) override;
    float getMaxLinearVelocity() override;
    void setMaxAngularVelocity(float max) override;
    float getMaxAngularVelocity() override;

    ~RigidBodyMotionEntity() override;

    bool init(const RigidBodyInstanceParam& params, sead::Heap* heap) override;
    void getRotation(hkQuaternionf* quat) override;
    void setTimeFactor(float factor) override;
    float getTimeFactor() override;

    void freeze(bool freeze, bool preserve_velocities, bool preserve_max_impulse) override;
    void resetFrozenState() override {
        mLinearVelocity.set(0, 0, 0);
        mAngularVelocity.set(0, 0, 0);
    }

    bool applyLinearImpulse(const sead::Vector3f& impulse);
    bool applyAngularImpulse(const sead::Vector3f& impulse);
    bool applyPointImpulse(const sead::Vector3f& impulse, const sead::Vector3f& point);

    void setMass(float mass);
    float getMass() const;
    float getMassInv() const;

    void setInertiaLocal(const sead::Vector3f& inertia);
    void getInertiaLocal(sead::Vector3f* inertia) const;

    void setLinearDamping(float value);
    float getLinearDamping() const;
    void setAngularDamping(float value);
    float getAngularDamping() const;
    void setGravityFactor(float value);
    float getGravityFactor() const;

    float getWaterBuoyancyScale() const { return mWaterBuoyancyScale; }
    void setWaterBuoyancyScale(float scale) { mWaterBuoyancyScale = scale; }

    float getWaterFlowEffectiveRate() const { return mWaterFlowEffectiveRate; }
    void setWaterFlowEffectiveRate(float rate) { mWaterFlowEffectiveRate = rate; }

    float getMagneMassScalingFactor() const { return mMagneMassScalingFactor; }
    void setMagneMassScalingFactor(float factor) { mMagneMassScalingFactor = factor; }

    float getFrictionScale() const { return mFrictionScale; }
    void setFrictionScale(float scale) { mFrictionScale = scale; }

    float getRestitutionScale() const { return mRestitutionScale; }
    void setRestitutionScale(float scale) { mRestitutionScale = scale; }

    float getMaxImpulse() const { return mMaxImpulse; }
    void setMaxImpulse(float max) { mMaxImpulse = max; }

    float getColImpulseScale() const { return mColImpulseScale; }
    void setColImpulseScale(float scale) { mColImpulseScale = scale; }

    void processUpdateFlags();
    void updateRigidBodyMotionExceptState();
    void updateRigidBodyMotionExceptStateAndVel();

    bool registerAccessor(RigidBodyMotionSensor* accessor);
    bool deregisterAccessor(RigidBodyMotionSensor* accessor);
    bool deregisterAllAccessors();
    void copyTransformToAllLinkedBodies();
    void copyMotionToAllLinkedBodies();

    bool hasFlag(Flag flag) const { return mFlags.isOn(flag); }
    void setFlag(Flag flag) { mFlags.set(flag); }
    void resetFlag(Flag flag) { mFlags.reset(flag); }
    void changeFlag(Flag flag, bool on) { mFlags.change(flag, on); }

    auto& getContactFlags() { return mContactFlags; }
    auto& getContactFlags() const { return mContactFlags; }

    static void setImpulseEpsilon(float epsilon);
    static void setDefaultMaxImpulse(float max_impulse);

private:
    hkpMotion*
    getHkBodyMotionOrLocalMotionIf(RigidBody::MotionFlag use_local_motion_condition) const {
        if (hasMotionFlagSet(use_local_motion_condition))
            return mMotion;
        return getRigidBodyMotion();
    }

    bool arePropertyChangesBlocked() const { return mBody->hasFlag(RigidBody::Flag::Frozen); }

    sead::Vector3f mLinearVelocity = sead::Vector3f::zero;
    float mLinearDamping{};
    sead::Vector3f mAngularVelocity = sead::Vector3f::zero;
    float mAngularDamping{};
    sead::Vector3f mInertiaLocal = sead::Vector3f::zero;
    float mMass{};
    float mGravityFactor{};
    float mMaxImpulseCopy{};
    hkpMotion* mMotion{};
    sead::FixedPtrArray<RigidBodyMotionSensor, 8> mLinkedAccessors;
    float mWaterBuoyancyScale = 1.0f;
    float mWaterFlowEffectiveRate = 1.0f;
    float mMagneMassScalingFactor = 1.0f;
    float mFrictionScale = 1.0f;
    float mRestitutionScale = 1.0f;
    float mMaxImpulse = -1.0f;
    float mColImpulseScale = 1.0f;
    sead::TypedBitFlag<ContactFlag, sead::Atomic<u32>> mContactFlags;
    sead::TypedBitFlag<Flag, sead::Atomic<u32>> mFlags;
    /// Only zero-initialised by the constructor; no decompiled function reads it.
    u32 _cc{};
    sead::CriticalSection mCS;
};

}  // namespace ksys::phys
