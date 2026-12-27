#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/System/actMessageReceiverGerudoHeroSoulGift.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::act {

/// Damage status used by site bosses. It owns the electric shock effect that plays while the
/// boss is stunned.
class SiteBossDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(SiteBossDamageStatus, DamageStatus)
public:
    explicit SiteBossDamageStatus(ksys::act::Actor* owner) : DamageStatus(owner) {}
    ~SiteBossDamageStatus() override;

    bool init(sead::Heap* heap) override;
    void reset() override;
    void updateFromActor() override;
    bool receiveMessage(const ksys::Message& message) override;
    void updateStatus() override;

    void stopElectricShockEffect();

private:
    void applyElectricShockStatusAndEmitEffect();

    /* 0x1c */ bool mElectricShockDisabled{};
    /* 0x20 */ MessageReceiverGerudoHeroSoulGift mGerudoHeroReceiver;
    /* 0x58 */ eft::Effect mElectricShockEffect;
};
KSYS_CHECK_SIZE_NX150(SiteBossDamageStatus, 0x78);

}  // namespace uking::act
