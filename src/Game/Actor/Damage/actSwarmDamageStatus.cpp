#include "Game/Actor/Damage/actSwarmDamageStatus.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"

namespace uking::act {

bool SwarmDamageStatus::init(sead::Heap* heap) {
    return true;
}

void SwarmDamageStatus::reset() {
    mStatusFlags.makeAllZero();
    mSpreadsStatusDamageToUnits.makeAllZero();
}

static void resetReceiver(MessageReceiverLink& receiver) {
    receiver.mReceived = false;
    receiver.mLink.reset();
    receiver.resetPayload();
}

void SwarmDamageStatus::updateStatus() {
    if (mGerudoHeroReceiver.mReceived) {
        if (const auto* param = getDamageParam(); param && param->mGerudoHeroAffect.ref()) {
            const auto* damage_param = getDamageParam();
            const s32 damage = damage_param ? damage_param->mGerudoHeroDamage.ref() : 0;
            DamageRequest request;
            request.status = Electric;
            request.damage = damage;
            request.attackAttr = 0x800;
            request.causeFlags = 0x80;
            requestDamage(request);
        }
        resetReceiver(mGerudoHeroReceiver);
    }
    updateStatusDamageFromChemicalContacts();
    applyStatusDamageFromChemicalHit();
}

static void discharge(ksys::chm::Object* object) {
    object->updateEnergyDensity(object->getDischargeEnergy(), 1.0f, 1.0f);
}

void SwarmDamageStatus::clearChemicalStatusDamage(s32 state, s32 slot) {
    mStatusFlags.resetBit(state);
    if (slot < 0)
        return;
    auto* chemical = mOwner->getChemical();
    if (!chemical)
        return;
    auto* object = chemical->getStuff(slot);
    if (!object)
        return;

    switch (state) {
    case Freeze:
        object->reset();
        break;
    case Electric:
        discharge(object);
        break;
    case Fire:
        object->resetElementState();
        break;
    }
}

void SwarmDamageStatus::clearChemicalStatusDamageAll(s32 state) {
    mStatusFlags.resetBit(state);
    auto* chemical = mOwner->getChemical();
    if (!chemical)
        return;
    const s32 count = chemical->mNumExtraStuff;
    for (s32 i = 0; i < count; ++i) {
        auto* object = chemical->getStuff(i);
        if (!object)
            return;
        switch (state) {
        case Fire:
            object->resetElementState();
            break;
        case Freeze:
            object->reset();
            break;
        case Electric:
            discharge(object);
            break;
        }
    }
}

inline void SwarmDamageStatus::applyFireStatusDamage(s32 slot) {
    const auto* param = getDamageParam();
    if (!param || !param->mBurnable.ref())
        return;

    DamageRequest request;
    request.status = Fire;
    const auto* damage = getDamageParam();
    request.damage = damage ? damage->mBurnDamage.ref() : 0;
    mFireSlot = slot;
    requestDamage(request);
    mStatusFlags.setBit(Fire);
}

inline void SwarmDamageStatus::applyFreezeStatusDamage(s32 slot) {
    const auto* param = getDamageParam();
    if (!param || !param->mIceable.ref())
        return;

    DamageRequest request;
    request.status = Freeze;
    const auto* damage = getDamageParam();
    request.damage = damage ? damage->mIceDamage.ref() : 0;
    mFreezeSlot = slot;
    requestDamage(request);
    mStatusFlags.setBit(Freeze);
}

void SwarmDamageStatus::applyElectricStatusDamage(s32 slot) {
    auto* owner = mOwner;
    const auto* param = getDamageParam();
    if (!param || !param->mElectricable.ref())
        return;

    if (slot > 0) {
        if (auto* chemical = owner->getChemical()) {
            if (auto* object = chemical->getStuff(slot))
                discharge(object);
        }
    }
    DamageRequest request;
    request.status = Electric;
    const auto* damage = getDamageParam();
    request.damage = damage ? damage->mElectricDamage.ref() : 0;
    mElectricSlot = slot;
    requestDamage(request);
    mStatusFlags.setBit(Electric);
}

void SwarmDamageStatus::startStatus(s32 status) {
    switch (status) {
    case Freeze:
        if (const auto* param = getDamageParam(); param && param->mIceable.ref())
            applyFreezeStatusDamage(-1);
        break;
    case Electric:
        if (const auto* param = getDamageParam(); param && param->mElectricable.ref())
            applyElectricStatusDamage(-1);
        break;
    case Fire:
        if (const auto* param = getDamageParam(); param && param->mBurnable.ref())
            applyFireStatusDamage(-1);
        break;
    }
}

void SwarmDamageStatus::endStatus(s32 status) {
    mStatusFlags.resetBit(status);
}

void SwarmDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

}  // namespace uking::act
