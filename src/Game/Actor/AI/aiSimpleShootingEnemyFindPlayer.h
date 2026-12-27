#pragma once

#include "Game/Actor/AI/aiEnemyBaseFindPlayer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SimpleShootingEnemyFindPlayer : public EnemyBaseFindPlayer {
    SEAD_RTTI_OVERRIDE(SimpleShootingEnemyFindPlayer, EnemyBaseFindPlayer)
public:
    explicit SimpleShootingEnemyFindPlayer(const InitArg& arg);
    ~SimpleShootingEnemyFindPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    f32 getAttackRange() const override;
    bool canAttackTarget() const override;
    bool isTargetReachable(bool include_weapon_range) const override;
    bool isNoticePosReachableMaybe() const override;
    bool isTargetStateLost(s32 state) const override;
    bool shouldEnd() const override;

protected:
    void calc_() override;

    // static_param at offset 0x140
    const float* mShootBaseDist_s{};
    // static_param at offset 0x148
    const float* mShootDistRatio_s{};
};
KSYS_CHECK_SIZE_NX150(SimpleShootingEnemyFindPlayer, 0x150);

}  // namespace uking::ai
