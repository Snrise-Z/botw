#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyPursuingAttackCheck : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyPursuingAttackCheck, ksys::act::ai::Ai)
public:
    explicit EnemyPursuingAttackCheck(const InitArg& arg);
    ~EnemyPursuingAttackCheck() override;

    bool isFinished() const override;
    bool isFailed() const override;
    bool isChangeable() const override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// Switches to the pursuit attack child and arms the interval timer with a random delay.
    void changeToPursuitAttack();

    /// Returns whether the enemy's target is facing away while standing in the enemy's front cone.
    bool isTargetFacingAwayInFrontCone();

    // static_param at offset 0x38
    const int* mPursuingAttackInterval_s{};
    // static_param at offset 0x40
    const int* mPursuingAttackIntervalRand_s{};
    // static_param at offset 0x48
    const float* mPursuingAttackStartAng_s{};
    // static_param at offset 0x50
    const float* mAttackAng_s{};
    // 0x58
    ksys::Timer mTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(EnemyPursuingAttackCheck, 0x68);

}  // namespace uking::ai
