#pragma once

#include "Game/Actor/AI/aiEnemyDefaultReaction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::act {
class DamageManagerBase;
}

namespace uking::ai {

class PriestBossShadowClonesReaction : public EnemyDefaultReaction {
    SEAD_RTTI_OVERRIDE(PriestBossShadowClonesReaction, EnemyDefaultReaction)
public:
    explicit PriestBossShadowClonesReaction(const InitArg& arg);
    ~PriestBossShadowClonesReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool handleDamageInCurrentState(uking::act::DamageManagerBase* damage_mgr,
                                    s32 damage_type) override;

protected:
    void calc_() override;

    /// Checks whether the clone is running one of the shock children, the unit is in sync mode and
    /// the damage that hit the clone came from the player, and stores the result in
    /// @a mIsInShockChildForDamage.
    void isInShockChildForDamage();

    // aitree_variable at offset 0x68
    void* mPriestBossMetaAIUnit_a{};
    // 0x70: result of the last isInShockChildForDamage check.
    bool mIsInShockChildForDamage{};
};
KSYS_CHECK_SIZE_NX150(PriestBossShadowClonesReaction, 0x78);

}  // namespace uking::ai
