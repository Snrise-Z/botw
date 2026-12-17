#pragma once

#include <prim/seadBitFlag.h>
#include <thread/seadCriticalSection.h>
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actMotorcycleBoneKeys.h"
#include "Game/Actor/actMotorcycleWheel.h"
#include "Game/Actor/actMotorcycleWheelContactListener.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacterParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::act {

/// The Master Cycle Zero actor.
class Motorcycle : public DynamicActor {
    SEAD_RTTI_OVERRIDE(Motorcycle, DynamicActor)
public:
    /// Flags that describe the motorcycle's contact layer state.
    enum MotorcycleFlag {
        /// Set while the motorcycle is knocked over.
        KnockedDown = 8,
        /// Set while the motorcycle has fallen over.
        FallenOver = 9,
        /// Set while the motorcycle is spinning in a donut.
        DonutSpinning = 11,
        /// Set while the motorcycle is drifting (see updateDrift()).
        Drifting = 17,
        /// Requests a jump; consumed by the jump logic.
        RequestJump = 18,
        /// Set while the motorcycle's rigid bodies are fixed.
        RigidBodiesFixed = 20,
        /// Overrides the contact layers and makes every body collide with everything.
        ContactLayerOverride = 22,
        /// Skips the parked state when set.
        SkipParkedState = 23,
        /// Set while the chassis has a contact.
        HasChassisContact = 25,
        /// Set while the motorcycle is crashed.
        Crash = 26,
        /// Set while a requested facing direction is pending.
        RequestedFacingDir = 28,
        /// Set while the drift charge is active; used together with Drifting.
        DriftCharging = 37,
        /// Set while the motorcycle is hidden; makes every body collide with everything.
        Hidden = 44,
        /// Whether the chassis should collide with the player.
        FrontWheelContact = 45,
        /// Whether the chassis should collide with ragdolls.
        RearWheelContact = 46,
    };

    /// Motion state of the motorcycle; see updateMotionStateAndPosture().
    enum class MotionState : s32 {
        Grounded = 0,
        Airborne = 1,
        Landing = 2,
        AirborneSteer = 3,
        WheelieLaunch = 4,
        Wheelie = 5,
        WheeliePeak = 6,
        WheelieLanding = 7,
    };

    /// Throttle transition state used by the engine sound.
    enum class ThrottleState : s32 {
        Idle = 0,
        Pressed = 1,
        Released = 2,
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

    ksys::phys::NavMeshCharacter* getNavMeshCharacter() override;
    Rideable::ProcLink* getRiderLink() override;

    /// Recomputes the contact layers of the chassis and wheels.
    void updateBodyContactLayers();

    /// Sets the warp effect value that is applied on the next calc.
    void setWarpEffectValue(f32 value);
    bool isFellOverMaybe() const;
    bool isDonutSpinning() const;
    f32 getAirPitchStick() const;
    void hideMaybe();
    void showMaybe();
    void requestJump();
    void setSkipParkedStateMaybe();
    void setAccelMaybe(f32 accel);
    f32 getBrakeInput() const;
    void setRigidBodiesDynamic();
    void setRigidBodiesFixed();
    sead::Vector3f getChassisUpDir() const;
    void getChassisCenterOfMass(sead::Vector3f* out) const;
    sead::Vector3f getChassisCenterOfMassVec() const;
    f32 getDriftRateMaybe() const;
    f32 getFrontSteerAngleForAS() const;
    f32 getTurnRateNormalized() const;
    f32 getWheelieAngleRateMaybe() const;

    // Virtuals added by Motorcycle (not present in the base classes).
    virtual f32 getWarpEffectValue();
    /// Fills in the nav mesh parameters that the motorcycle uses while it is parked.
    virtual void fillParkedNavMeshParam(ksys::phys::NavMeshCharacterParam& param);

private:
    void searchModelHandles();

    /// Computes the front wheel's anchor and suspension positions from the chassis transform.
    void calcFrontWheelAnchorPos(sead::Vector3f* suspension_pos, sead::Vector3f* anchor_pos);
    /// Computes the rear wheel's anchor and suspension positions from the chassis transform.
    void calcRearWheelAnchorPos(sead::Vector3f* suspension_pos, sead::Vector3f* anchor_pos);

    /* 0x0b90 */ u8 _b90[0x20];
    /// Smoothed left stick Y; used as the air pitch input.
    /* 0x0bb0 */ f32 mSmoothedStickY{};
    /// Raw left stick X.
    /* 0x0bb4 */ f32 mLeftStickX{};
    /// The chassis' main rigid body ("Body" of "MotorcycleChassis").
    /* 0x0bb8 */ ksys::phys::RigidBody* mChassisBody{};
    /// The chassis' target rigid body ("Tgt" of "MotorcycleChassis").
    /* 0x0bc0 */ ksys::phys::RigidBody* mTgtBody{};
    /* 0x0bc8 */ u8 _bc8[0x1b0];
    /* 0x0d78 */ u8 _d78[0x24];
    /// Set while the motorcycle is charging a wheelie.
    /* 0x0d9c */ bool mWheelieCharging{};
    /* 0x0d9d */ u8 _d9d[0x33];
    /* 0x0dd0 */ MotorcycleWheel* mFrontWheel{};
    /* 0x0dd8 */ MotorcycleWheel* mRearWheel{};
    /// Constraints that limit the wheels' travel.
    /* 0x0de0 */ ksys::phys::Constraint* mFrontWheelConstraint{};
    /* 0x0de8 */ ksys::phys::Constraint* mRearWheelConstraint{};
    /* 0x0df0 */ u8 _df0[0x10];
    /// Angular rate used by the wheelie pitch angle calculation.
    /* 0x0e00 */ f32 mWheelieAngleRate{};
    /* 0x0e04 */ u8 _e04[0x38];
    /// Throttle input.
    /* 0x0e3c */ f32 mAccelInput{};
    /* 0x0e40 */ u8 _e40[0x0c];
    /// Brake input.
    /* 0x0e4c */ f32 mBrakeInput{};
    /* 0x0e50 */ u8 _e50[0x04];
    /// Chassis speed in km/h.
    /* 0x0e54 */ f32 mSpeedKmh{};
    /// Signed speed along the chassis' forward direction.
    /* 0x0e58 */ f32 mSignedSpeed{};
    /* 0x0e5c */ u8 _e5c[0x18];
    /// Front wheel steering angle.
    /* 0x0e74 */ f32 mFrontSteerAngle{};
    /// Chassis turn rate.
    /* 0x0e78 */ f32 mTurnRate{};
    /* 0x0e7c */ u8 _e7c[0x94];
    /// Current motion state; see MotionState.
    /* 0x0f10 */ MotionState mMotionState{};
    /* 0x0f14 */ u8 _f14[0x0c];
    /* 0x0f20 */ f32 mFrontDriftRate{};
    /* 0x0f24 */ u8 _f24[0x24];
    /* 0x0f48 */ f32 mRearDriftRate{};
    /* 0x0f4c */ u8 _f4c[0x3c];
    /// Contact layer state; see MotorcycleFlag.
    /* 0x0f88 */ sead::BitFlag64 mFlags{};
    /* 0x0f90 */ u8 _f90[0x114];
    /// Throttle transition state; see ThrottleState.
    /* 0x10a4 */ ThrottleState mThrottleState{};
    /* 0x10a8 */ u8 _10a8[0x40];
    /// Serialises writes to the contact layers.
    /* 0x10e8 */ sead::CriticalSection mContactLayerLock;
    /// Set when a new warp effect value has been set but not applied yet.
    /* 0x1128 */ bool mWarpEffectPending{};
    /* 0x1129 */ u8 _1129[0x03];
    /// The warp effect value applied on the next calc.
    /* 0x112c */ f32 mWarpEffectValue{};
    /* 0x1130 */ u8 _1130[0x80];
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
