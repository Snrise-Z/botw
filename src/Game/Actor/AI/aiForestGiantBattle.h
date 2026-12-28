#pragma once

#include "Game/Actor/AI/aiEnemyBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class ForestGiantBattle : public EnemyBattle {
    SEAD_RTTI_OVERRIDE(ForestGiantBattle, EnemyBattle)
public:
    explicit ForestGiantBattle(const InitArg& arg);
    ~ForestGiantBattle() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    bool canAttack() override;
    bool isTargetInAttackAngle() override;
    void setAttackParams(ksys::act::ai::InlineParamPack* params) override;

protected:
    // static_param at offset 0x90
    const float* mForceAttackArea_s{};
};
KSYS_CHECK_SIZE_NX150(ForestGiantBattle, 0x98);

}  // namespace uking::ai
