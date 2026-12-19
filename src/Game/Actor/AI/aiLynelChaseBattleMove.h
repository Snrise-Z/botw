#pragma once

#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LynelChaseBattleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LynelChaseBattleMove, ksys::act::ai::Ai)
public:
    explicit LynelChaseBattleMove(const InitArg& arg);
    ~LynelChaseBattleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Returns the distance zone to the enemy target: 0 when the target is further along the
    /// actor's front axis than the speed-up distance, 2 when it is closer than the slow-down
    /// distance, 1 when it is in between, and 3 when the actor has no enemy target.
    s32 getTargetDistanceZone();

    // static_param at offset 0x38
    const float* mSlowDownDist_s{};
    // static_param at offset 0x40
    const float* mSpeedUpDist_s{};
    // static_param at offset 0x48
    const float* mBaseDist_s{};
    // static_param at offset 0x50
    const float* mOutDist_s{};
    // static_param at offset 0x58
    const float* mCloseStartDist_s{};
    // 0x60: counts down after the AI is entered; the gear level is only adjusted while it has run
    // out.
    uking::ActorTimer mTimer;
};
KSYS_CHECK_SIZE_NX150(LynelChaseBattleMove, 0x78);

}  // namespace uking::ai
