#include "Game/Actor/actLastBoss.h"

#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

LastBoss::LastBoss(const CreateArg& arg) : Enemy(arg), mDamageCallback(this) {
    mField14c8 = 0;
    mField14d0 = 0;
    mSecondHalfPhase = 0;
    mStateFlags.makeAllZero();
    mSlowTimeLock = 0;
    mField14f0 = 0.0f;
}

LastBoss::~LastBoss() = default;

LastBoss* LastBoss::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) LastBoss(arg);
}

void LastBoss::enterCalcSetup() {
    Enemy::enterCalcSetup();

    mSecondHalfPhase = 0;
    mStateFlags.makeAllZero();

    const s32 max_life = getMaxLife();    s32* life = getLife();
    *life = max_life + getNumberOfClearedRemains() * -1000;

    mDamageCallback.mField34 = 0;
    mDamageCallback.mField38 = 0;
    mDamageCallback.mField4c = 0;
    mDamageCallback.mFlags = 0;
    mField14f0 = 100.0f;
}

void LastBoss::forwardEventJoinRequest(void* request) {
    if (!sead::DynamicCast<ksys::act::Actor>(this))
        return;

    for (auto& entry : mPartsActorList) {
        ksys::act::ActorLinkConstDataAccess accessor;
        auto* actor =
            sead::DynamicCast<ksys::act::Actor>(entry->mLink.getProc(nullptr, nullptr));
        if (actor)
            actor->forwardEventJoinRequest(request);
    }
}

void LastBoss::preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    setter->set(0x20, 0x10);
    mStateFlags.resetBit(7);
    Enemy::preCalcBegin(setter);
}

void LastBoss::postCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    setter->set(0x20, 0x10);
}

bool LastBoss::isGuard() {
    return false;
}

bool LastBoss::isGuardJust() {
    return (mDamageCallback.mFlags & 1) != 0;
}

bool LastBoss::isLifeAtOrBelowMaxRatio(f32 ratio) {
    s32* life = getLife();
    const f32 current = life ? static_cast<f32>(*life) : 1.0f;
    const s32 max_life = getMaxLife();
    const s32 remains = getNumberOfClearedRemains();
    return current <= static_cast<f32>(max_life + remains * -1000) * ratio;
}

bool LastBoss::isGivenLifeAtOrBelowMaxRatio(f32 ratio, s32 life) {
    const s32 max_life = getMaxLife();
    const s32 remains = getNumberOfClearedRemains();
    return static_cast<f32>(life) <= static_cast<f32>(max_life + remains * -1000) * ratio;
}

void LastBoss::stunEnd() {
    auto* status = sead::DynamicCast<LastBossDamageStatus>(getDamageStatus());
    if (status)
        status->stopElectricShockEffect();
}

void LastBoss::disableElectricShockDamage() {
    auto* status = sead::DynamicCast<LastBossDamageStatus>(getDamageStatus());
    if (status)
        status->setElectricShockDisabled(true);
}

void LastBoss::unloadResidentEventsA() {
    if (mAuraEventB.isLoaded())
        mAuraEventB.unloadEvent();
    if (mAuraEventC.isLoaded())
        mAuraEventC.unloadEvent();
    if (mAuraEventD.isLoaded())
        mAuraEventD.unloadEvent();
}

void LastBoss::unloadResidentEventsB() {
    if (mGanonDeadEvent.isLoaded())
        mGanonDeadEvent.unloadEvent();
    if (mDemo145Event.isLoaded())
        mDemo145Event.unloadEvent();
}

void LastBoss::loadAuraResidentEventsIfNeeded(const sead::SafeString& event_a,
                                              const sead::SafeString& event_b,
                                              const sead::SafeString& event_c,
                                              const sead::SafeString& event_d) {
    if (mStateFlags.isOnBit(15))
        return;

    mStateFlags.setBit(15);

    {
        ksys::evt::Metadata metadata(event_a.cstr(), event_b.cstr());
        mAuraEventB.initWithEvent_(this, &metadata);
        mAuraEventB.loadEvent();
    }
    {
        ksys::evt::Metadata metadata(event_a.cstr(), event_c.cstr());
        mAuraEventC.initWithEvent_(this, &metadata);
        mAuraEventC.loadEvent();
    }
    {
        ksys::evt::Metadata metadata(event_a.cstr(), event_d.cstr());
        mAuraEventD.initWithEvent_(this, &metadata);
        mAuraEventD.loadEvent();
    }
}

void LastBoss::callHyruleCastleGanonDeadAndDemo145DemosIfDead() {
    if (mStateFlags.isOnBit(16))
        return;

    mStateFlags.setBit(16);

    {
        ksys::evt::Metadata metadata("HyruleCastle", "GanonDead");
        mGanonDeadEvent.initWithEvent_(this, &metadata);
        mGanonDeadEvent.loadEvent();
    }
    {
        ksys::evt::Metadata metadata("Demo145_0", "Demo145_0");
        mDemo145Event.initWithEvent_(this, &metadata);
        mDemo145Event.loadEvent();
    }
}

bool LastBoss::transitionToSecondHalf(f32 ratio, const sead::SafeString& event_a,
                                      const sead::SafeString& event_b,
                                      const sead::SafeString& event_c,
                                      const sead::SafeString& event_d) {
    loadAuraResidentEventsIfNeeded(event_a, event_b, event_c, event_d);

    if (mStateFlags.isOnBit(0))
        return false;

    if (!transitionToSecondHalf_(ratio))
        return false;

    mStateFlags.setBit(0);
    return true;
}

bool LastBoss::transitionToSecondHalf_(f32 ratio) {
    s32* life = getLife();
    const f32 current = life ? static_cast<f32>(*life) : 1.0f;
    const s32 max_life = getMaxLife();
    const s32 remains = getNumberOfClearedRemains();

    if (current > static_cast<f32>(max_life + remains * -1000) * ratio)
        return false;

    if (mStateFlags.isOnBit(3)) {
        mStateFlags.setBit(14);
        return false;
    }

    if (mStateFlags.isOnBit(4))
        return true;

    ksys::evt::ResidentEvent* event;
    if (mDamageCallback.mFlags & 0x10)
        event = &mAuraEventD;
    else if (mSecondHalfPhase == 1)
        event = &mAuraEventC;
    else
        event = &mAuraEventB;

    if (!event->callEvent(true))
        return false;

    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&PlayerInfo::getSomeProcLink(), &accessor);
        const MesTransceiverId* id = accessor.getMessageTransceiverId();
        sendMessageMaybe(*id, ksys::MessageType(0x80000b2), nullptr, true);
    }

    for (auto& entry : mPartsActorList) {
        if (!entry->mLink.hasProcInCalcState())
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&entry->mLink, &accessor);
        if (accessor.isStateCalc())
            accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }

    auto* status = sead::DynamicCast<LastBossDamageStatus>(getDamageStatus());
    if (status)
        status->stopElectricShockEffect();

    removeTgtRigidBodiesFromWorld(this);

    mDamageCallback.mFlags &= ~u16(0x300);

    if (mAuraEventB.isLoaded())
        mAuraEventB.unloadEvent();
    if (mAuraEventC.isLoaded())
        mAuraEventC.unloadEvent();
    if (mAuraEventD.isLoaded())
        mAuraEventD.unloadEvent();

    callHyruleCastleGanonDeadAndDemo145DemosIfDead();

    status = sead::DynamicCast<LastBossDamageStatus>(getDamageStatus());
    if (status)
        status->setElectricShockDisabled(true);

    return true;
}

void LastBoss::endSlowTime(bool fade) {
    while (mSlowTimeLock != 0) {
    }
    mSlowTimeLock = 1;

    if (mStateFlags.isOnBit(6)) {
        ksys::VFR::instance()->endSlowTime(4);
        if (mPhysics)
            mPhysics->setUseSystemTimeFactor(true);
        if (!fade)
            ui::fadeSlowEffect();

        mStateFlags.changeBit(6, false);
        mStateFlags.setBit(7);
        mDamageCallback.mFlags &= ~u16(0x40);
    }

    while (mSlowTimeLock != 1) {
    }
    mSlowTimeLock = 0;
}

void LastBoss::playBarrierOnAS() {
    if (mStateFlags.isOnBit(17))
        return;

    s32* life = getLife();
    if (life && *life == 0)
        return;

    mStateFlags.setBit(17);

    if (!mASList)
        return;

    const sead::SafeString& current = mASList->x_1(1, 0);
    if (current != "Barrier_On")
        mASList->startAnimationMaybe(-1.0f, -1.0f, "Barrier_On", 1, 0, true);
}

void LastBoss::update() {
    if (!mStateFlags.isOnBit(17)) {
        if (!mASList)
            return;

        const sead::SafeString& current = mASList->x_1(1, 0);
        if (current != "Barrier_Off" && current != "Barrier_Off_AtSlow")
            return;
    } else {
        mStateFlags.resetBit(17);

        if (!mASList)
            return;

        s32* life = getLife();
        if (life && *life == 0) {
            mASList->startAnimationMaybe(-1.0f, -1.0f, "Barrier_Off_Damage_Last", 1, 0, true);
            return;
        }
    }

    mASList->startAnimationMaybe(-1.0f, -1.0f,
                                 isSlowTimeMaybe() ? "Barrier_Off_AtSlow" : "Barrier_Off", 1, 0,
                                 true);
}

}  // namespace uking::act
