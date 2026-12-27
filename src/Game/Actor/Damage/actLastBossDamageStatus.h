#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/System/actMessageReceiverGerudoHeroSoulGift.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::act {

/// Handles the Gerudo hero's electric shock during the final boss fight.
class LastBossDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(LastBossDamageStatus, DamageStatus)
public:
    explicit LastBossDamageStatus(ksys::act::Actor* owner) : DamageStatus(owner) {}
    ~LastBossDamageStatus() override;

    bool init(sead::Heap* heap) override;
    void reset() override;
    void updateFromActor() override;
    bool receiveMessage(const ksys::Message& message) override;
    void updateStatus() override;

    void stopElectricShockEffect();
    void setElectricShockDisabled(bool disabled) { mElectricShockDisabled = disabled; }

private:
    void applyGerudoHeroElectricShockWithLastBossFlags();

    /* 0x1c */ bool mElectricShockDisabled{};
    /* 0x20 */ MessageReceiverGerudoHeroSoulGift mGerudoHeroReceiver;
    /* 0x58 */ eft::Effect mElectricShockEffect;
};
KSYS_CHECK_SIZE_NX150(LastBossDamageStatus, 0x78);

}  // namespace uking::act
