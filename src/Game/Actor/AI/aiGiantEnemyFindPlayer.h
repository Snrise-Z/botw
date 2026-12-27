#pragma once

#include "Game/Actor/AI/aiEnemyBaseFindPlayer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GiantEnemyFindPlayer : public EnemyBaseFindPlayer {
    SEAD_RTTI_OVERRIDE(GiantEnemyFindPlayer, EnemyBaseFindPlayer)
public:
    explicit GiantEnemyFindPlayer(const InitArg& arg);
    ~GiantEnemyFindPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool canAttackTarget() const override;
    bool isTargetReachable(bool include_weapon_range) const override;
    bool isNoticePosReachableMaybe() const override;

protected:
    void calc_() override;
};

}  // namespace uking::ai
