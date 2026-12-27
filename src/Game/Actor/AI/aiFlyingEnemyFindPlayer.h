#pragma once

#include "Game/Actor/AI/aiEnemyBaseFindPlayer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class FlyingEnemyFindPlayer : public EnemyBaseFindPlayer {
    SEAD_RTTI_OVERRIDE(FlyingEnemyFindPlayer, EnemyBaseFindPlayer)
public:
    explicit FlyingEnemyFindPlayer(const InitArg& arg);
    ~FlyingEnemyFindPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool canAttackTarget() const override;
    bool isTargetReachable(bool include_weapon_range) const override;
    bool isNoticePosReachableMaybe() const override;
    bool isOnImpassableGround() const override;

protected:
    void calc_() override;

    bool isLineOfSightClear(const sead::Vector3f& target_pos) const;
};

}  // namespace uking::ai
