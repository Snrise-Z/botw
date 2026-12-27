#include "Game/Actor/Damage/actLastBossDamageStatus.h"
#include "Game/Actor/Damage/actSiteBossDamageStatus.h"

#include "Game/Actor/actLastBoss.h"
#include "Game/Actor/actSiteBoss.h"
#include "KingSystem/Resource/Actor/resResourceDamageParam.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::act {

static void resetShockReceiver(MessageReceiverLink& receiver) {
    receiver.mReceived = false;
    receiver.mLink.reset();
    receiver.resetPayload();
}

void LastBossDamageStatus::reset() {
    stopElectricShockEffect();
}

void LastBossDamageStatus::stopElectricShockEffect() {
    if (mElectricShockEffect.isValid())
        mElectricShockEffect.fadeXLink();
}

void LastBossDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

bool LastBossDamageStatus::receiveMessage(const ksys::Message& message) {
    return mGerudoHeroReceiver.receiveGerudoHeroSoulGift(message);
}

// NON_MATCHING: The receiver address is computed at the resetPayload call rather than
// saved across the electric shock and link reset calls.
void LastBossDamageStatus::updateStatus() {
    auto& receiver = mGerudoHeroReceiver;
    if (receiver.mReceived) {
        applyGerudoHeroElectricShockWithLastBossFlags();
        resetShockReceiver(receiver);
    }
}

void LastBossDamageStatus::applyGerudoHeroElectricShockWithLastBossFlags() {
    const auto* param = getDamageParam();
    if (!param || !param->mGerudoHeroAffect.ref() || mElectricShockDisabled)
        return;

    const auto* damage_param = getDamageParam();
    const s32 damage = damage_param ? damage_param->mGerudoHeroDamage.ref() : 0;
    DamageRequest request;
    request.status = 4;
    request.damage = damage;
    request.attackAttr = 4;
    request.causeFlags = 0x80;
    requestDamage(request);

    if (auto* boss = sead::DynamicCast<LastBoss>(mOwner))
        boss->onGerudoHeroElectricShock();
    if (!mElectricShockEffect.isValid())
        ksys::xlink::xlinkSearchAndEmit(mOwner, "ElectricShock", ksys::xlink::SearchType::Both,
                                        &mElectricShockEffect);
}

bool SiteBossDamageStatus::init(sead::Heap* heap) {
    return true;
}

void SiteBossDamageStatus::reset() {
    stopElectricShockEffect();
}

void SiteBossDamageStatus::stopElectricShockEffect() {
    if (mElectricShockEffect.isValid())
        mElectricShockEffect.fadeXLink();
}

void SiteBossDamageStatus::updateFromActor() {
    DamageStatus::updateFromActor();
}

bool SiteBossDamageStatus::receiveMessage(const ksys::Message& message) {
    return mGerudoHeroReceiver.receiveGerudoHeroSoulGift(message);
}

// NON_MATCHING: The receiver address is computed at the resetPayload call rather than
// saved across the electric shock and link reset calls.
void SiteBossDamageStatus::updateStatus() {
    auto& receiver = mGerudoHeroReceiver;
    if (receiver.mReceived) {
        applyElectricShockStatusAndEmitEffect();
        resetShockReceiver(receiver);
    }
}

void SiteBossDamageStatus::applyElectricShockStatusAndEmitEffect() {
    const auto* param = getDamageParam();
    if (!param || !param->mGerudoHeroAffect.ref() || mElectricShockDisabled)
        return;

    const auto* damage_param = getDamageParam();
    const s32 damage = damage_param ? damage_param->mGerudoHeroDamage.ref() : 0;
    DamageRequest request;
    request.status = 4;
    request.damage = damage;
    request.attackAttr = 4;
    request.causeFlags = 0x180;
    requestDamage(request);

    if (auto* boss = sead::DynamicCast<SiteBoss>(mOwner); boss && boss->mStateFlags.isOffBit(9))
        boss->mFlags.setBit(26);
    if (!mElectricShockEffect.isValid())
        ksys::xlink::xlinkSearchAndEmit(mOwner, "ElectricShock", ksys::xlink::SearchType::Both,
                                        &mElectricShockEffect);
}

}  // namespace uking::act
