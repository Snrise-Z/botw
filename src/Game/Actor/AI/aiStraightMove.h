#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StraightMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StraightMove, ksys::act::ai::Ai)
public:
    explicit StraightMove(const InitArg& arg);
    ~StraightMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    /// Switches to the "移動" (move) child AI, passing @a pos as both its "TargetPos" and its
    /// "MoveAwayFromPos" parameters.
    virtual void changeToMove(const sead::Vector3f& pos);

protected:
    /// Picks a random move target position around the actor: the actor's position is offset by a
    /// random distance in [@a dist_min, @a dist_max] along the actor's front direction projected
    /// onto the gravity plane, rotated by a random angle in [@a angle_min, @a angle_max] to either
    /// side.
    void calcRandomMoveTargetPos(sead::Vector3f& pos, f32 angle_min, f32 angle_max, f32 dist_min,
                                 f32 dist_max);

    // static_param at offset 0x38
    const float* mAngleLimit_s{};
    // static_param at offset 0x40
    const float* mDistanceMax_s{};
    // static_param at offset 0x48
    const float* mDistanceMin_s{};
    // static_param at offset 0x50
    const float* mRetryAngleMax_s{};
    // static_param at offset 0x58
    const float* mRetryAngleMin_s{};
    // static_param at offset 0x60
    const bool* mIsRetryMove_s{};
};
KSYS_CHECK_SIZE_NX150(StraightMove, 0x68);

}  // namespace uking::ai
