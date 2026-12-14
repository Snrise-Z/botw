#pragma once

#include <container/seadSafeArray.h>

#include "Game/Actor/AI/aiBreathAttackEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::ai {

class EnemySomeIgniteBattle : public BreathAttackEnemyBattle {
    SEAD_RTTI_OVERRIDE(EnemySomeIgniteBattle, BreathAttackEnemyBattle)
public:
    explicit EnemySomeIgniteBattle(const InitArg& arg);
    ~EnemySomeIgniteBattle() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    void changeToAttack() override;
    bool canStartAttack() override;
    void createBreathActor() override;
    void updateBreathActorCreation() override;
    bool isBreathActorReady() override;

protected:
    // static_param at offset 0xb0
    const int* mIgniteNum_s{};
    // 0xb8
    sead::SafeArray<ksys::act::BaseProcHandle, 5> mIgniteHandles;
};
KSYS_CHECK_SIZE_NX150(EnemySomeIgniteBattle, 0x108);

}  // namespace uking::ai
