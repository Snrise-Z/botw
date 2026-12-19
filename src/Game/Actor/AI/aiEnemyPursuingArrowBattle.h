#pragma once

#include "Game/Actor/AI/aiBokoblinArrowBattle.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class EnemyPursuingArrowBattle : public BokoblinArrowBattle {
    SEAD_RTTI_OVERRIDE(EnemyPursuingArrowBattle, BokoblinArrowBattle)
public:
    explicit EnemyPursuingArrowBattle(const InitArg& arg);
    ~EnemyPursuingArrowBattle() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// Switches to the pursuit shot child, passing the adjusted target position to it.
    void changeToPursuitShotChild();

    // static_param at offset 0x128
    const int* mPursuingAttackInterval_s{};
    // static_param at offset 0x130
    const int* mPursuingAttackIntervalRand_s{};
    // static_param at offset 0x138
    const float* mPursuingAttackStartDist_s{};
    // static_param at offset 0x140
    const float* mPursuingAttackStartAng_s{};
    /// Counts down the remaining delay before another pursuit shot may be started.
    // 0x148
    ksys::Timer mPursuingAttackTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(EnemyPursuingArrowBattle, 0x158);

}  // namespace uking::ai
