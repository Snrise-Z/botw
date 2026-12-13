#pragma once

#include <math/seadVector.h>

#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SandwormBattle : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SandwormBattle, ksys::act::ai::Ai)
public:
    explicit SandwormBattle(const InitArg& arg);
    ~SandwormBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Picks between attacking and preparing for the next attack, depending on the battle state.
    void changeToBattleAttackOrPrepare();
    /// Switches to the "戦闘攻撃" child, passing it the target's position.
    void changeToBattleAttack();
    /// Switches to the "戦闘準備" child, passing it the target's position.
    void changeToBattlePrepare();
    /// Whether the target lies inside the actor's attack cone and the path to it is clear.
    bool isTargetInFrontAndReachable();
    /// Whether the target is currently charging up a large attack.
    bool isTargetTakingLargeDamage();
    /// Writes the current position of the actor's enemy target to @a pos.
    void getTargetPos(sead::Vector3f* pos);

    // static_param at offset 0x38
    const float* mAttackAngle_s{};
    // static_param at offset 0x40
    const float* mAttackInterval_s{};
    // static_param at offset 0x48
    const float* mAttackIntervalRand_s{};
    // static_param at offset 0x50
    const float* mBattleFailTimer_s{};
    // 0x58
    ActorTimer mAttackIntervalTimer;
    // 0x70
    ActorTimer mBattleFailTimer;
};
KSYS_CHECK_SIZE_NX150(SandwormBattle, 0x88);

}  // namespace uking::ai
