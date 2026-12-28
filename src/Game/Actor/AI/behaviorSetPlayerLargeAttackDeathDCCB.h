#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::behavior {

class SetPlayerLargeAttackDeathDCCB : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetPlayerLargeAttackDeathDCCB, SetDamageCallback)
public:
    explicit SetPlayerLargeAttackDeathDCCB(const InitArg& arg);
    ~SetPlayerLargeAttackDeathDCCB() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    ksys::act::DamageCallback* getDamageCallback() override;

private:
    class DamageCallback : public ksys::act::DamageCallback {
        SEAD_RTTI_OVERRIDE(DamageCallback, ksys::act::DamageCallback)
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };

    DamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetPlayerLargeAttackDeathDCCB, 0x58);

}  // namespace uking::behavior
