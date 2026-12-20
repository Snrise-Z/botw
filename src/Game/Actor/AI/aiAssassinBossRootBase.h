#pragma once

#include "Game/Actor/AI/aiEnemyRoot.h"
#include "Game/Actor/AI/aiMessageReceiverBossAwake.h"
#include "Game/Actor/AI/aiMessageReceiverBossSleep.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::ai {

class AssassinBossRootBase : public EnemyRoot {
    SEAD_RTTI_OVERRIDE(AssassinBossRootBase, EnemyRoot)
public:
    /// Damage callback that adjusts the damage that counts towards the change-mode life
    /// threshold of the boss.
    class DamageCallbackA : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x24
        s32 mChangeModeHp{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackA, 0x28);

    /// Damage callback that scales the damage dealt by the boss's own rock ball.
    class DamageCallbackB : public ksys::act::DamageCallback {
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;

        // 0x24
        s32 mRockBallDamage{};
    };
    KSYS_CHECK_SIZE_NX150(DamageCallbackB, 0x28);

    explicit AssassinBossRootBase(const InitArg& arg);
    ~AssassinBossRootBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

    /// Returns whether the boss should switch to the force-warp-avoid child.
    virtual bool shouldForceWarpAvoid();
    /// Changes to the "強制ワープ回避" (force warp avoid) child, targeting the player's position.
    virtual void changeToForceWarpAvoid();
    /// Changes to the "呼ばれ" (called) child.
    virtual void changeToCalled();
    /// Unregisters the change-mode damage callback.
    void removeDamageCallback();
    /// Registers the change-mode damage callback with the given life threshold.
    void registerChangeModeHpCallback(s32 hp);

protected:
    // static_param at offset 0x1d8
    const int* mRockBallDamage_s{};
    // static_param at offset 0x1e0
    const float* mChangeModeLifeRatio_s{};
    // 0x1e8
    MessageReceiverBossSleep mBossSleep;
    // 0x220
    MessageReceiverBossAwake mBossAwake;
    // 0x258
    f32 mTimer{};
    // 0x260
    DamageCallbackA mDamageCallbackA;
    // 0x288
    DamageCallbackB mDamageCallbackB;
};
KSYS_CHECK_SIZE_NX150(AssassinBossRootBase, 0x2b0);

}  // namespace uking::ai
