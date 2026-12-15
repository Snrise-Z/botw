#pragma once

#include <prim/seadBitFlag.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacterParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::act {

/// The Havok contact listener attached to a wheel's rigid body. The physics system owns it; only
/// its destructor is needed here.
class MotorcycleWheelContactListener {
public:
    ~MotorcycleWheelContactListener();
};

/// One of the Master Cycle Zero's wheels. Initialised by initMotorcycleWheel().
struct MotorcycleWheel {
    /* 0x000 */ ksys::phys::RigidBody* mBody{};
    /* 0x008 */ u8 _08[0x140];
    /// The wheel's hinge and suspension constraints.
    /* 0x148 */ ksys::phys::Constraint* mConstraintA{};
    /* 0x150 */ ksys::phys::Constraint* mConstraintB{};
    /// Listener that unregisters the wheel's rigid body from its physics entity on destruction.
    /* 0x158 */ MotorcycleWheelContactListener* mContactListener{};
    /* 0x160 */ u8 _160[0x50];
};
KSYS_CHECK_SIZE_NX150(MotorcycleWheel, 0x1b0);

/// The motorcycle's bone access keys and bind data. Initialised and destroyed by
/// initMotorcycleBoneKeys()/destroyMotorcycleBoneKeys(), so its layout is not modelled here.
struct MotorcycleBoneKeys {
    /* 0x000 */ u8 mData[0x430];
};
KSYS_CHECK_SIZE_NX150(MotorcycleBoneKeys, 0x430);

/// Initialises the motorcycle's bone access keys.
void initMotorcycleBoneKeys(MotorcycleBoneKeys* keys);
/// Destroys the motorcycle's bone access keys.
void destroyMotorcycleBoneKeys(MotorcycleBoneKeys* keys);

/// The Master Cycle Zero actor.
class Motorcycle : public DynamicActor {
    SEAD_RTTI_OVERRIDE(Motorcycle, DynamicActor)
public:
    /// Flags that describe the motorcycle's contact layer state.
    enum MotorcycleFlag {
        /// Overrides the contact layers and makes every body collide with everything.
        ContactLayerOverride = 22,
        /// Set while the motorcycle is crashed.
        Crash = 26,
        /// Set while the motorcycle is hidden; makes every body collide with everything.
        Hidden = 44,
        /// Whether the chassis should collide with the player.
        FrontWheelContact = 45,
        /// Whether the chassis should collide with ragdolls.
        RearWheelContact = 46,
    };

    /// Registered as a contact point callback for the motorcycle's rigid bodies.
    class ContactCallback : public ksys::phys::ContactPointInfo::ContactCallback {
    public:
        bool invoke(ksys::phys::ContactPointInfo::ShouldDisableContact* should_disable,
                    const ksys::phys::ContactPointInfo::Event& event) override;
    };

    explicit Motorcycle(const CreateArg& arg);
    ~Motorcycle() override;

    static Motorcycle* construct(const CreateArg& arg, sead::Heap* heap);

    void onPreDeleteStart_(PrepareArg& arg) override;
    void preDelete2_(const PreDeleteArg& arg) override;
    bool shouldUnload(u32* out_reason) override;
    bool handleActorMessage(const ksys::Message* message) override;
    InitResult init_() override;

    /// Recomputes the contact layers of the chassis and wheels.
    void updateBodyContactLayers();

    // Virtuals added by Motorcycle (not present in the base classes).
    virtual f32 getWarpEffectValue();
    /// Fills in the nav mesh parameters that the motorcycle uses while it is parked.
    virtual void m164(ksys::phys::NavMeshCharacterParam& param);

private:
    void searchModelHandles();

    /* 0x0b90 */ u8 _b90[0x28];
    /// The chassis' main rigid body ("Body" of "MotorcycleChassis").
    /* 0x0bb8 */ ksys::phys::RigidBody* mChassisBody{};
    /// The chassis' target rigid body ("Tgt" of "MotorcycleChassis").
    /* 0x0bc0 */ ksys::phys::RigidBody* mTgtBody{};
    /* 0x0bc8 */ u8 _bc8[0x1b0];
    /* 0x0d78 */ u8 _d78[0x58];
    /* 0x0dd0 */ MotorcycleWheel* mFrontWheel{};
    /* 0x0dd8 */ MotorcycleWheel* mRearWheel{};
    /// Constraints that limit the wheels' travel.
    /* 0x0de0 */ ksys::phys::Constraint* mFrontWheelConstraint{};
    /* 0x0de8 */ ksys::phys::Constraint* mRearWheelConstraint{};
    /* 0x0df0 */ u8 _df0[0x198];
    /// Contact layer state; see MotorcycleFlag.
    /* 0x0f88 */ sead::BitFlag64 mFlags{};
    /* 0x0f90 */ u8 _f90[0x158];
    /// Serialises writes to the contact layers.
    /* 0x10e8 */ sead::CriticalSection mContactLayerLock;
    /* 0x1128 */ u8 _1128[0x88];
    /* 0x11b0 */ MotorcycleBoneKeys mBoneKeys;
    /* 0x15e0 */ u8 _15e0[0x38];
    /// The user tag attached to the chassis and wheel bodies.
    /* 0x1618 */ ksys::act::PhysicsUserTag* mUserTag{};
    /* 0x1620 */ u8 _1620[0x8];
    /// Contact point callbacks registered on the rigid bodies.
    /* 0x1628 */ ContactCallback mFrontWheelContactCallback;
    /* 0x1630 */ ContactCallback mRearWheelContactCallback;
    /* 0x1638 */ ContactCallback mChassisContactCallback;
    /* 0x1640 */ u8 _1640[0x8];
    /// The link to the rideable component that manages the rider.
    /* 0x1648 */ Rideable::ProcLink* mRiderLink{};
    /// The character used to move the motorcycle over the nav mesh while it is parked.
    /* 0x1650 */ ksys::phys::NavMeshCharacter* mNavMeshCharacter{};
    /* 0x1658 */ u8 _1658[0x18];
};
KSYS_CHECK_SIZE_NX150(Motorcycle, 0x1670);

}  // namespace uking::act
