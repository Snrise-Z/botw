#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

class HeldState;

/// The carried (lifted/held) state of an actor that is picked up by another actor.
class CarriedData {
public:
    enum class Flag : u8 {
        /// The carrier is not carrying the actor: it either has no carrier, or the carrier is a
        /// player that is not holding anything.
        CarrierNotCarrying = 1 << 0,
        /// The carrier is not in the air.
        CarrierNotInAir = 1 << 1,
        /// The actor's model opacity and Invisible flag were taken from the carrier.
        SyncedOpacityWithCarrier = 1 << 2,
        /// The actor's "IsUpdateOffsetEachFrame" liftable parameter is set.
        UpdateOffsetEachFrame = 1 << 3,
        /// The actor's matrix reached the lift offset (see moveCarriedMtxTowardsLiftOffsetMaybe).
        AtLiftOffset = 1 << 4,
        /// The actor's name is "CarryBox".
        IsCarryBox = 1 << 5,
        /// Set while the actor's rigid body has the NoCharStandingOn flag set by this class.
        ChangedNoCharStandingOn = 1 << 6,
        /// Set while the actor has been dropped (see updateIsDroppedFlag).
        IsDropped = 1 << 7,
    };

    explicit CarriedData(ksys::act::Actor* actor);
    ~CarriedData();

    /// Called by the constraint subclass to make the carried actor inherit the carrier's gravity
    /// and velocity. Does nothing in the base class.
    virtual void updateGravityAndInheritVelocity(ksys::act::Actor* carrier) {}
    virtual void reset();

    /// Moves the actor's matrix into the coordinate space of the carrier's bone by applying the
    /// inverse of @a carrier_mtx.
    sead::Matrix34f calcActorMtxInCarrierBoneSpace(const sead::Matrix34f& carrier_mtx) const;
    /// Sets the rotation speed from the actor's lift rotation offset and lift rotation frame.
    void setRotSpeedFromLiftRotFrameMaybe(f32 lift_rot_offset, f32 lift_rot_frame);
    void onCarryStart();
    void onHeldMaybe();
    void updateNoContactFrameCount();
    void updateLiftOffsetMtxMaybe();
    /// Disables the actor's collisions if a dynamic body is between it and its carrier.
    void checkDynamicBodyBetweenCarrier(const sead::Matrix34f& mtx);
    /// Registers the contact point callback if the actor is blocked by a dynamic body.
    void registerContactPointCallbackIfBlocked();
    /// Updates the contact point callback after the carrier stopped carrying the actor.
    void updateContactPointCallback();
    void unregisterContactPointCallback();
    /// Updates the IsDropped flag from the actor's drop data and revival state.
    void updateIsDroppedFlag();

    ksys::act::Actor* getActor() const { return mActor; }

protected:
    /* 0x08 */ ksys::act::Actor* mActor;
    /// Number of consecutive frames the actor has not touched anything; 9999 means "a long time".
    /* 0x10 */ s32 mNoContactFrameCount{};
    /// Rotation speed in radians per frame, computed from the lift rotation offset and frame.
    /* 0x14 */ f32 mRotSpeed{0.5235988f};
    /// Maximum speed at which the actor is moved towards the lift offset.
    /* 0x18 */ f32 mMoveSpeed{10.0f};
    /// Maximum impulse the actor's body had before the carry started.
    /* 0x1c */ f32 mSavedMaxImpulse{-1.0f};
    /// Angular damping the actor's body had before the carry started.
    /* 0x20 */ f32 mSavedAngularDamping{};
    /// Linear damping the actor's body had before the carry started.
    /* 0x24 */ f32 mSavedLinearDamping{};
    /// Value of the chemical's lightning strike timer before the carry started.
    /* 0x28 */ f32 mSavedChemicalValue{1.0f};
    /* 0x2c */ sead::TypedBitFlag<Flag, u8> mFlags{};
};
KSYS_CHECK_SIZE_NX150(CarriedData, 0x30);

}  // namespace uking::act
