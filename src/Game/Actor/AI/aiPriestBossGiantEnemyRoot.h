#pragma once

#include "Game/Actor/AI/aiPriestBossActorEnemyRoot.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class PriestBossGiantEnemyRoot : public PriestBossActorEnemyRoot {
    SEAD_RTTI_OVERRIDE(PriestBossGiantEnemyRoot, PriestBossActorEnemyRoot)
public:
    explicit PriestBossGiantEnemyRoot(const InitArg& arg);
    ~PriestBossGiantEnemyRoot() override;

    /// Damage callback that drops the damage dealt by the boss's own iron ball.
    class DamageCallbackB : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

    private:
        /// Checks whether the damage source recorded by the damage manager is the boss's iron
        /// ball and stores the result in mIsIronBallAttack.
        /// The body (0x710051a6b8) has not been decompiled yet; only its signature is known.
        void updateIsIronBallAttack();

        /// Whether the damage that is currently being processed came from the iron ball.
        // 0x24
        s32 mIsIronBallAttack{1};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackB, 0x28);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x230
    const int* mInvalidateIronBallDamageFrame_s{};
    // aitree_variable at offset 0x238
    bool* mPriestBossDownSideASPlaying_a{};
    // aitree_variable at offset 0x240
    void* mPriestBossMetaAIUnit_a{};
};

}  // namespace uking::ai
