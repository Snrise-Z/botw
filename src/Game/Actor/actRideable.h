#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/actRideableBase.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

class HorseReins;

/// A rideable actor (e.g. a horse) that can be mounted by another actor.
class Rideable : public RideableBase {
    SEAD_RTTI_OVERRIDE(Rideable, RideableBase)
public:
    /// Links the rideable actor to the actor riding it and tracks its ride state.
    class ProcLink {
    public:
        /// @return the name of the bone the rider is attached to.
        const sead::SafeString& getRiderAttachBoneName() const;

        /// @return the type of the animal that is currently ridden.
        u32 getRiddenAnimalType() const;
        /// @return whether the rideable actor is the horse that is currently active.
        bool isActiveHorse() const;

        virtual ~ProcLink();

        virtual void init();
        virtual void onActorInitMaybe();
        /// @return whether the rideable is an animal (true for horses and the other rideable
        /// creatures, false for the Master Cycle).
        virtual bool isAnimalMaybe();
        virtual void calcMaybe();
        virtual void m6_null();

        /// Sets the ride state that is applied to the rideable actor.
        virtual bool setRideState(u64 state);
        /// Links @a rider to the rideable actor, or clears the rider when @a rider is null.
        void setRider(ksys::act::Actor* rider);

        virtual void markAsHorseMgrHorseMaybe();
        /// @return whether the rideable may randomly become alert.
        virtual bool isAlertEnabledMaybe();
        virtual f32 getAlertProbability();
        virtual f32 getAlertFramesMin();
        virtual f32 getAlertFramesMax();
        /// @return the Y offset of the bone that the rider is bound to.
        virtual f32 getRiderBindOffsetY();
        virtual bool handleMessageMaybe(const ksys::Message& message);
        virtual void m15_null();
        virtual void m16_null();

        /// The current ride state (low byte) and ride state flags (upper bytes).
        // 0x08
        sead::Atomic<u32> mRideState;
        /// The ride state stored by `setRideState` once a mount transition from the idle state
        /// has been applied; it is left untouched when the rideable is dismounted again.
        // 0x0c
        u32 mAppliedRideState;
        // 0x10
        sead::Atomic<u32> mFlags;
        // 0x14
        u32 _14;
        // 0x18
        ksys::act::Actor* mActor;
        // 0x20
        ksys::act::BaseProcLink mRider;
        // 0x30
        u64 _30;
        // 0x38
        u32 _38;
    };
    KSYS_CHECK_SIZE_NX150(ProcLink, 0x40);

    ~Rideable() override;

    void init() override;
    void calc() override;
    void updatePositionMaybe() override;
    void updateAS() override;
    void handleMessage(const ksys::Message& message) override;
    void setAirTimeThreshold() override;

    /// @return whether the rideable can use the gear-top (spur) boost.
    virtual bool canUseGearTopMaybe();
    virtual f32 getGearTopInterval();
    virtual s32 getGearTopChargeNum();
    virtual void setExtraChargeNum(s32 num);
    virtual s32 getExtraChargeNum();
    /// @return the number of calm-down frames the animal needs before it can be tamed.
    s32 getCalmDownNum() const;
    virtual void setRideState(u64 state);

    /// @return the currently effective gear of the rideable.
    virtual s32 getEffectiveGear();  // 0xb8
    // 0xc0: virtuals whose purpose has not been determined yet.
    virtual void clearFlagMaybe();
    virtual void nullsubMaybe();
    virtual f32 getAlertProbability();  // 0xd0
    virtual f32 getAlertFramesMin();
    virtual f32 getAlertFramesMax();
    virtual void setFamiliarity(f32 familiarity);  // 0xe8
    virtual void addFamiliarity(f32 familiarity);
    virtual f32 getFamiliarity();                  // 0xf8
    virtual f32 getFamiliarityIncreasePerFrame();  // 0x100
    virtual f32 getFamiliarityIncreaseSootheAtFirstRun();
    virtual f32 getFamiliarityIncreaseSootheAfterRun();
    virtual f32 getFamiliarityIncreaseSootheAfterGearTop();
    virtual f32 getFamiliarityIncreaseSootheAfterJump();
    virtual f32 getFamiliarityIncreaseSootheWhileResisting();
    virtual f32 getFamiliarityIncreaseEat();  // 0x130

    /// @return the actor that holds the reins, or nullptr if there is none.
    virtual HorseReins* getReinsActor();  // 0x138
    /// @return the actor holding the mane, or nullptr if there is none.
    virtual HorseReins* getManeGrabbedActor();  // 0x140
    /// @return the actor of the saddle, or nullptr if there is none.
    virtual HorseReins* getSaddleActor();  // 0x148

    ProcLink& getProcLink() { return mProcLink; }
    const ProcLink& getProcLink() const { return mProcLink; }

    // 0x180
    ProcLink mProcLink;

    // 0x1c0: fields that have not been decompiled yet.
    u8 _1c0[0x279 - 0x1c0];  // 0x1c0
    /// The movement type requested by the current ride input; a negative value means no input is
    /// requested (see uking::act::setRideInputMoveType).
    s8 mRideInputMoveType;  // 0x279
};

/// Disables the attention clients used while riding the given rideable.
void disableRideAttentionClients(Rideable::ProcLink* link);
/// Re-enables the attention clients used while riding the given rideable.
void enableRideAttentionClients(Rideable::ProcLink* link);

}  // namespace uking::act
