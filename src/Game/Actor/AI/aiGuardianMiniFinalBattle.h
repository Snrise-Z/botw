#pragma once

#include <math/seadVector.h>

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class GuardianMiniFinalBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(GuardianMiniFinalBattle, EnemyBattle)
public:
    /// Overrides the damage type of hits taken while the battle sign is shown.
    class DamageCallbackA : public ksys::act::DamageCallback {
    public:
        explicit DamageCallbackA(GuardianMiniFinalBattle* owner) : mOwner(owner) {}

        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        GuardianMiniFinalBattle* mOwner{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackA, 0x30);

    /// Clears the minimum damage of hits with reaction type 9 to 11 and overrides their damage
    /// type while the battle sign is shown.
    class DamageCallbackB : public ksys::act::DamageCallback {
    public:
        explicit DamageCallbackB(GuardianMiniFinalBattle* owner) : mOwner(owner) {}

        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x28
        GuardianMiniFinalBattle* mOwner{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackB, 0x30);

    explicit GuardianMiniFinalBattle(const InitArg& arg);
    ~GuardianMiniFinalBattle() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;
    void changeToBattleAttack() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Changes to the "戦闘予兆移動" (battle omen move) child, passing it the enemy target
    /// position.
    void changeToBattleSignMoveChild();
    /// Changes to the "戦闘予兆開始" (battle omen start) child and registers the damage callbacks
    /// of the omen phase.
    void changeToBattleOmenStart();
    /// Resets the arm animation sequences that are played as partial animations.
    void resetArmPartialAnims();
    /// Starts the flash shader and final mode colour animations.
    void playFinalModeColorAS();

    // static_param at offset 0x90
    const int* mASSlotRight_s{};
    // static_param at offset 0x98
    const int* mASSlotLeft_s{};
    // static_param at offset 0xa0
    const int* mASSlotBack_s{};
    // static_param at offset 0xa8
    const int* mAttackHitNum_s{};
    // static_param at offset 0xb0
    const bool* mIsPreAttackMove_s{};
    // static_param at offset 0xb8
    const float* mRotNeckRate_s{};
    // aitree_variable at offset 0xc0
    int* mGuardianMiniChanceTimeState_a{};
    /// The actor's home position; the vertical component is replaced with the actor's current
    /// height when changing to the battle sign move child.
    // 0xc8
    sead::Vector3f mHomePos{0, 0, 0};
    /// Number of line beam hits received; compared against the AttackHitNum static parameter.
    // 0xd4
    s32 mAttackHitCount{};
    /// Set when the final battle switches to the attack phase.
    // 0xd8
    bool mIsBattleAttackStarted{};
    // DamageCallbackA registered with event id 4
    // 0xe0
    DamageCallbackA mDamageCallbackA;
    // DamageCallbackB registered with event id 5
    // 0x110
    DamageCallbackB mDamageCallbackB;
};
KSYS_CHECK_SIZE_NX150(GuardianMiniFinalBattle, 0x140);

}  // namespace uking::ai
