#pragma once

#include <math/seadVector.h>
#include "Game/Actor/AI/aiPriestBossFormation.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class PriestBossCircleFormationShoot : public PriestBossFormation {
    SEAD_RTTI_OVERRIDE(PriestBossCircleFormationShoot, PriestBossFormation)
public:
    explicit PriestBossCircleFormationShoot(const InitArg& arg);
    ~PriestBossCircleFormationShoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool checkFormationStepFinished() override;
    void changeToAttack() override;
    void changeToWait() override;

    // static_param at offset 0x80
    const float* mHomingAttackTime_s{};
    // 0x88: counts down while the attack child is running
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(PriestBossCircleFormationShoot, 0x98);

}  // namespace uking::ai
