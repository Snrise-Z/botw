#pragma once

#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::ai {

class PriestBossGiantReaction : public EnemyDefaultReaction {
    SEAD_RTTI_OVERRIDE(PriestBossGiantReaction, EnemyDefaultReaction)
public:
    explicit PriestBossGiantReaction(const InitArg& arg);
    ~PriestBossGiantReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleDamageInCurrentState(uking::act::DamageManagerBase* damage_mgr,
                                    s32 damage_type) override;
    void changeToDamageReaction(uking::act::DamageManagerBase* damage_mgr, s32 damage_type,
                                bool is_silent_kill,
                                ksys::act::ai::InlineParamPack* params) override;

    // aitree_variable at offset 0x68
    bool* mPriestBossUrbosasFuryEShock_a{};
    /// The "ElectricShock" effect that plays while the giant is shocked by Urbosa's Fury.
    // 0x70
    eft::Effect mEffect{};
    /// Set while the damage the giant is taking is Urbosa's Fury damage; when it is set, the
    /// ElectricShock effect is emitted on the giant.
    // 0x90
    bool mIsUrbosasFuryShock{};
};
KSYS_CHECK_SIZE_NX150(PriestBossGiantReaction, 0x98);

}  // namespace uking::ai
