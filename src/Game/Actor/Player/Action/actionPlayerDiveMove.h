#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerDiveMove : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerDiveMove, PlayerAction)
public:
    explicit PlayerDiveMove(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    /// How far the dive towards the target position has progressed.
    enum class Phase : s32 {
        /// Waiting for the player to turn towards the target position.
        Turn = 0,
        /// Dashing towards the target position.
        Dash = 1,
    };

    // static_param at offset 0x20
    const float* mAnmDrivenDist_s{};
    // static_param at offset 0x28
    const float* mFinishDist_s{};
    // dynamic_param at offset 0x30
    sead::Vector3f* mTargetPos_d{};
    Phase mPhase = Phase::Turn;  // 0x38
};

}  // namespace uking::action
