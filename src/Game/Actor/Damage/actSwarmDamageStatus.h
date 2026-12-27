#pragma once

#include <prim/seadBitFlag.h>

#include "Game/Actor/Damage/actDamageStatus.h"
#include "Game/Actor/System/actMessageReceiverGerudoHeroSoulGift.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Unlike EnemyDamageStatus, a swarm tracks the unit affected by each elemental status.
class SwarmDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(SwarmDamageStatus, DamageStatus)
public:
    explicit SwarmDamageStatus(ksys::act::Actor* owner) : mOwner(owner) {}
    ~SwarmDamageStatus() override;

    bool init(sead::Heap* heap) override;
    void reset() override;
    void updateFromActor() override;
    bool receiveMessage(const ksys::Message& message) override;
    void updateStatus() override;
    void setChemicalImmune(bool immune) override;
    void startStatus(s32 status) override;
    void endStatus(s32 status) override;

    void clearChemicalStatusDamage(s32 state, s32 slot);
    void clearChemicalStatusDamageAll(s32 state);

private:
    enum Status : s32 { Fire = 2, Freeze = 3, Electric = 4 };

    void updateStatusDamageFromChemicalContacts();
    void applyStatusDamageFromChemicalHit();
    void applyFireStatusDamage(s32 slot);
    void applyFreezeStatusDamage(s32 slot);
    void applyElectricStatusDamage(s32 slot);

    /* 0x08 */ sead::BitFlag16 mStatusFlags{};
    /* 0x0a */ sead::BitFlag8 mActorFlags{};
    /* 0x10 */ ksys::act::Actor* mOwner;
    /* 0x18 */ s32 mAttackInfoIndex = -1;

public:
    /// Index of the target body affected by each kind of elemental damage.
    /* 0x1c */ s32 mFreezeSlot = -1;
    /* 0x20 */ s32 mFireSlot = -1;
    /* 0x24 */ s32 mElectricSlot = -1;

    /// BeeSwarmRoot enables propagation to units whose chemical object has status bit 2 set.
    /* 0x28 */ sead::BitFlag8 mSpreadsStatusDamageToUnits{};

private:
    /* 0x30 */ MessageReceiverGerudoHeroSoulGift mGerudoHeroReceiver;
};
KSYS_CHECK_SIZE_NX150(SwarmDamageStatus, 0x68);

}  // namespace uking::act
