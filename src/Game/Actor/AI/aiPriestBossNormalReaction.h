#pragma once

#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::act {
class DynamicActor;
}

namespace uking::ai {

class PriestBossNormalReaction : public EnemyDefaultReaction {
    SEAD_RTTI_OVERRIDE(PriestBossNormalReaction, EnemyDefaultReaction)
public:
    /// The damage callback that is registered with the boss's damage manager. It turns the
    /// damage of an active full ragdoll into the damage flag the rest of the damage handling
    /// reads.
    class DamageCallback : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };

    explicit PriestBossNormalReaction(const InitArg& arg);
    ~PriestBossNormalReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool handleDamageInCurrentState(uking::act::DamageManagerBase* damage_mgr,
                                    s32 damage_type) override;
    void changeToDamageReaction(uking::act::DamageManagerBase* damage_mgr, s32 damage_type,
                                bool is_silent_kill,
                                ksys::act::ai::InlineParamPack* params) override;
    bool shouldDie() override;

protected:
    void calc_() override;

    // static_param at offset 0x68
    const bool* mIsUseQuickRecover_s{};
    // aitree_variable at offset 0x70
    bool* mPriestBossUrbosasFuryEShock_a{};
    // aitree_variable at offset 0x78
    void* mPriestBossMetaAIUnit_a{};
    // 0x80
    DamageCallback mDamageCallback{};
    /// The "ElectricShock" effect that plays while the boss is shocked by Urbosa's Fury.
    // 0xa8
    eft::Effect mEffect{};
    /// Set while the damage the boss is taking is Urbosa's Fury damage; when it is set, the
    /// ElectricShock effect is emitted on the boss.
    // 0xc8
    bool mIsUrbosasFuryShock{};
    /// Set while bit 16 of the boss unit's shared flags is on; the boss may then quick recover
    /// from a small-damage or blown-away reaction.
    // 0xc9
    bool mIsQuickRecoverEnabled{};
};
KSYS_CHECK_SIZE_NX150(PriestBossNormalReaction, 0xd0);

}  // namespace uking::ai
