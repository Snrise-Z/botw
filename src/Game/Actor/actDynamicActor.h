#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorContactCollector.h"

namespace uking::act {

class RagdollHelper;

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

    ksys::act::ActorContactCollector* getContactCollector() override;

    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    bool handleActorMessage(const ksys::Message* message) override;
    void preCalcBegin() override;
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

    /* 0x840 */ u8 _840[0x10];
    /* 0x850 */ u8 _850[0x8];
    /* 0x858 */ ksys::act::ActorContactCollector* mContactCollector{};
    /* 0x860 */ u8 _860[0x8];
    /* 0x868 */ RagdollHelper* mRagdollHelper{};
    /* 0x870 */ u8 _870[0xb90 - 0x870];
};
KSYS_CHECK_SIZE_NX150(DynamicActor, 0xb90);

}  // namespace uking::act
