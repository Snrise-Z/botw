#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SnowOctarockBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(SnowOctarockBattle, EnemyBattle)
public:
    explicit SnowOctarockBattle(const InitArg& arg);
    ~SnowOctarockBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void changeToBattleAttack() override;
    bool isReadyToAttack() override;
    void setAttackParams(ksys::act::ai::InlineParamPack* params) override;

protected:
    void calc_() override;

    // static_param at offset 0x90
    sead::SafeString mVacuumPartsKey_s{};
    // static_param at offset 0xa0
    sead::SafeString mShootActorKey_s{};
    // 0xb0
    /// How many times the battle attack was started while the enemy was not in combat state.
    s32 mNonCombatAttackCount{};
};
KSYS_CHECK_SIZE_NX150(SnowOctarockBattle, 0xb8);

}  // namespace uking::ai
