#pragma once

#include "Game/Actor/Damage/actDefenselessDamageCallback.h"
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::behavior {

class SetBasicThrownEnemyDCCallback : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetBasicThrownEnemyDCCallback, ksys::act::ai::Behavior)
public:
    explicit SetBasicThrownEnemyDCCallback(const InitArg& arg);
    ~SetBasicThrownEnemyDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    class DamageCallbackA : public ksys::act::DamageCallback {
        SEAD_RTTI_OVERRIDE(DamageCallbackA, ksys::act::DamageCallback)
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };

    class DamageCallbackB : public ksys::act::DamageCallback {
        SEAD_RTTI_OVERRIDE(DamageCallbackB, ksys::act::DamageCallback)
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };

    act::DefenselessDamageCallback mDefenselessCallback;
    DamageCallbackA mAttackStateChangeCallback;
    DamageCallbackB mFallDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetBasicThrownEnemyDCCallback, 0xa0);

}  // namespace uking::behavior
