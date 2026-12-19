#pragma once

#include "Game/Actor/AI/aiPriestBossFormation.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class PriestBossCircleFormationRush : public PriestBossFormation {
    SEAD_RTTI_OVERRIDE(PriestBossCircleFormationRush, PriestBossFormation)
public:
    explicit PriestBossCircleFormationRush(const InitArg& arg);
    ~PriestBossCircleFormationRush() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void changeToWait() override;
    void changeToAttack() override;
    bool checkFormationStepFinished() override;

protected:
    void calc_() override;

    // static_param at offset 0x80
    const float* mHomingAttackTime_s{};
    /// Counts down the remaining time during which the target position is forwarded to the
    /// attacking child.
    /* 0x88 */ ksys::Timer mTimer{};
};
KSYS_CHECK_SIZE_NX150(PriestBossCircleFormationRush, 0x98);

}  // namespace uking::ai
