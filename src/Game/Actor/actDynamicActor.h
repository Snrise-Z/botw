#pragma once

#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorContactCollector.h"

namespace uking {
class TravelerRoute;
}

namespace uking::act {

class RagdollHelper;
class SensorAttackInfo;

/// Describes an attack impulse before it is applied to an actor. A DynamicActor's impulse
/// delegate may adjust @a mImpulse before the impulse is applied.
struct AttackImpulseParams {
    /* 0x00 */ sead::Vector3f mImpulse = sead::Vector3f::zero;
    /* 0x0c */ sead::Vector3f mPosition = sead::Vector3f::zero;
    /* 0x18 */ SensorAttackInfo* mSourceInfo{};
    /* 0x20 */ bool mIsPlayerAttacker{};
    /* 0x21 */ bool mAdjustDirection{};
};

/// Only the parts of DynamicActor that are needed so far are modelled here.
class DynamicActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(DynamicActor, ksys::act::Actor)
public:
    explicit DynamicActor(const CreateArg& arg);
    ~DynamicActor() override;

    /// Creates the actor's attack component.
    bool constructActorAtk(sead::Heap* heap);
    /// Creates the actor's contact collector.
    bool initContactCollector(sead::Heap* heap);
    /// Destroys the actor's attack component.
    void destroyActorAtk();

    void onPreDeleteStart_(PrepareArg& arg) override;
    void onSleepRequested_(SleepWakeReason reason) override;
    void preDelete2_(const PreDeleteArg& arg) override;
    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;

    ksys::act::ActorContactCollector* getContactCollector() override;

    /// Enables or disables the actor's ragdoll mode.
    void setRagdollMode(bool enabled);

    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    bool handleActorMessage(const ksys::Message* message) override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    void preCalc() override;
    void postCalc() override;
    void postSensorCalc() override;

    // Virtuals added by DynamicActor (not present in Actor).
    virtual f32 getFallHighestPosY();
    virtual void clearElementState(u32 state);
    virtual void clearAllElementStates();
    virtual bool hasElementState(u32 state);
    virtual bool hasAnyElementState();
    virtual f32 getIceBreakDamageRatio();
    virtual bool isIceBreakableByAtk();
    virtual bool isElecCancelableByAtk();
    virtual void initLife();
    virtual bool createDamageMgr(sead::Heap* heap);
    virtual void destroyDamageMgr();
    virtual void* getElementState(u32 state);
    virtual void calcDamage();
    virtual void updateMtxFromControllerMaybe();
    virtual bool isForceSmallRagdoll();

    /* 0x840 */ TravelerRoute* mTravelerRoute{};
    /* 0x848 */ u8 _848[0x8];
    /* 0x850 */ u8 _850[0x8];
    /* 0x858 */ ksys::act::ActorContactCollector* mContactCollector{};
    /* 0x860 */ u8 _860[0x8];
    /* 0x868 */ RagdollHelper* mRagdollHelper{};
    /* 0x870 */ u8 _870[0xa69 - 0x870];
    /// Number of actors that are currently attached to this actor; incremented and decremented
    /// by the corresponding messages.
    /* 0xa69 */ u8 mAttachedActorCount{};
    /* 0xa6a */ u8 _a6a[0xa70 - 0xa6a];
    /// Called by applyAttackImpulse to let an AI adjust the impulse direction before it is
    /// applied. Registered by DgnObj_DLC_Faucet.
    /* 0xa70 */ sead::IDelegate1<AttackImpulseParams*>* mImpulseAdjustDelegate = nullptr;
    /* 0xa78 */ u8 _a78[0xb90 - 0xa78];
};
KSYS_CHECK_SIZE_NX150(DynamicActor, 0xb90);

}  // namespace uking::act
