#pragma once

#include <math/seadVector.h>
#include "Game/Actor/actCarriedData.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
namespace act {
class Actor;
}
namespace phys {
class FixedCs;
class RigidBody;
}  // namespace phys
}  // namespace ksys

namespace uking::act {

/// The physics constraint that attaches a carried actor to its carrier.
class CarriedDataConstraint : public CarriedData {
public:
    explicit CarriedDataConstraint(ksys::act::Actor* actor);
    ~CarriedDataConstraint();

    /// Creates the constraint that attaches the actor to its carrier.
    bool init(sead::Heap* heap);
    void destroyConstraint();
    /// Pre-deletion waits for the constraint to be disabled.
    bool isReadyForPreDelete() const;

    /// Records the mass and the local inertia of the actor's body before the actor is carried, so
    /// that restoreMassAndInertia can undo the constraint's changes to them.
    void saveMassAndInertia();
    /// Updates the mass the constraint applies to the actor's body from the carrier's mass.
    void updateConstraintMass();
    /// Records @a mass as the mass of the carrier and applies the mass the constraint derived
    /// from it to the actor's body.
    void setMassFromCarrierMass(f32 mass);
    /// Restores the mass and the local inertia that saveMassAndInertia recorded.
    void restoreMassAndInertia();

    /// Attaches the constraint to the bodies of the carried actor and of @a carrier.
    void attachConstraintToCarrier(ksys::act::Actor* carrier);
    /// Detaches the constraint from the carrier's body.
    void detachConstraint();
    bool isConstraintAttached() const;
    /// Moves the attachment frame of the constraint to the actor's matrix so that the actor is
    /// pulled towards @a body, the carrier's body.
    void updateConstraintPivot(ksys::phys::RigidBody* body);
    /// Points the actor's character controller along its linear velocity.
    void syncCharCtrlToLinearVelocity();

    void updateGravityAndInheritVelocity(ksys::act::Actor* carrier) override;
    /// Counts the frames the actor's body has been separated from the actor.
    void updateSeparationTimer();
    bool isBodyDisplacedFromActor() const;
    void reset() override;

private:
    /// Inertia that keeps the carried actor's body from rotating while the constraint changes
    /// its mass.
    static const sead::Vector3f cBodyInertia;

    /// The constraint that attaches the actor to its carrier.
    /* 0x30 */ ksys::phys::FixedCs* mConstraint = nullptr;
    /// The mass of the actor's body before the actor was carried.
    /* 0x38 */ f32 mSavedMass = 1.0f;
    /// The mass the constraint currently applies to the actor's body.
    /* 0x3c */ f32 mConstraintMass = 1.0f;
    /// The mass of the carrier, as passed to setMassFromCarrierMass.
    /* 0x40 */ f32 mCarrierMass = 1.0f;
    /// Number of frames the actor's body has been separated from the actor, from 0 to 15.
    /* 0x44 */ f32 mSeparationTimer = 0.0f;
    /// The local inertia of the actor's body before the actor was carried.
    /* 0x48 */ sead::Vector3f mSavedInertia{1.0f, 1.0f, 1.0f};
    /// The actor's "IsUse2MassConstraintMode" liftable parameter.
    /* 0x54 */ bool mIsUse2MassConstraintMode = false;
};
KSYS_CHECK_SIZE_NX150(CarriedDataConstraint, 0x58);

}  // namespace uking::act
