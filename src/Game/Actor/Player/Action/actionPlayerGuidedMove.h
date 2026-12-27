#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerGuidedMove : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerGuidedMove, PlayerAction)
public:
    explicit PlayerGuidedMove(const InitArg& arg);

    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Writes the position the guided move is heading to into @a pos.
    /// The base implementation has no target and returns false.
    virtual bool getTargetPos(sead::Vector3f* pos);

protected:
    void calc_() override;
    /// Refreshes the player's world goal and this action's relative target (0x71007e8c34).
    void updateGuidedTargetPos();

    /// Switches to DemoWait, clears the movement speed and finishes the action (0x71007e8d28).
    void finishGuidedMove();

    // static_param at offset 0x20
    const float* mDecSpdDist_s{};
    // dynamic_param at offset 0x28
    float* mStickValue_d{};
    // static_param at offset 0x30
    const float* mForceTurnDist_s{};
    // The stick value used as the minimum for the x axis of the guided move direction.
    f32 mStickValueX = 1.0f;  // 0x38
    // The stick value used as the minimum for the z axis of the guided move direction.
    f32 mStickValueZ = 1.0f;  // 0x3c
    // Distance to the target position; starts at a large sentinel so it is never in range.
    f32 mDistanceToTarget = 99999.0f;  // 0x40
    // Frames spent at or past the target position.
    s32 mFramesAtTarget = 0;  // 0x44
    // Whether the current move direction has reached the target position.
    bool mAtTarget = true;  // 0x48
    // Target position the guided move heads for, relative to the actor.
    sead::Vector3f mTargetPos = sead::Vector3f::zero;  // 0x4c
};

}  // namespace uking::action
