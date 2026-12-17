#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiNavMove.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class EnemyChaseTargetAndAction : public NavMove {
    SEAD_RTTI_OVERRIDE(EnemyChaseTargetAndAction, NavMove)
public:
    explicit EnemyChaseTargetAndAction(const InitArg& arg);
    ~EnemyChaseTargetAndAction() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;
    void searchTargetPos() override;
    void updateTarget() override;
    void onMoveFinished() override;

    /// Returns whether the target actor can be reached, either by distance or by a body hit.
    bool isTargetWithinReach();

    // static_param at offset 0x68
    const int* mRepathTime_s{};
    // static_param at offset 0x70
    const float* mLostDist_s{};
    // static_param at offset 0x78
    const float* mLostSpeed_s{};
    // static_param at offset 0x80
    const float* mLostAng_s{};
    // dynamic_param at offset 0x88
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x90: counts down the time until the path is searched again.
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(EnemyChaseTargetAndAction, 0xa0);

}  // namespace uking::ai
