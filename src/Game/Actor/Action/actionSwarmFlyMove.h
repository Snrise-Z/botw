#pragma once

#include "Game/Actor/Action/actionFlyMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class SwarmFlyMove : public FlyMoveBase {
    SEAD_RTTI_OVERRIDE(SwarmFlyMove, FlyMoveBase)
public:
    explicit SwarmFlyMove(const InitArg& arg);
    ~SwarmFlyMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void getTargetPosWithHeightOffset(sead::Vector3f* out) override;
    void getDirAndDistToTarget(sead::Vector3f* dir, f32* dist) override;

    /// Chases the swarm's move target towards the target position and direction of the actor and
    /// returns whether the swarm still has a valid move. Also called by the actions that build on
    /// this one.
    bool updateMoveTarget();

    // static_param at offset 0xc0
    const int* mIgnoreSensorTime_s{};
    // static_param at offset 0xc8
    const float* mSubAccRateMin_s{};
    // static_param at offset 0xd0
    const float* mSubAccRateMax_s{};
    // static_param at offset 0xd8
    const float* mMaterialAnimFrame_s{};
    // static_param at offset 0xe0
    sead::SafeString mMaterialAnimName_s{};

    /// The target position with the target height offset added, chased towards the swarm's move
    /// target. It is refreshed on enter.
    /* 0xf0 */ sead::Vector3f mTargetPos;
    /// The direction to the target, chased towards the direction of the swarm's move.
    /* 0xfc */ sead::Vector3f mDirToTarget;
    /// The distance to the target.
    /* 0x108 */ f32 mDistToTarget{};
    /// Time since the action was entered. While it is below mIgnoreSensorTime_s, the action stays
    /// alive even if the swarm has no valid move left.
    /* 0x10c */ ksys::Timer mSensorTimer{};
    /// Whether mMaterialAnimName_s is applied to the swarm units when the action is entered.
    /* 0x118 */ bool mIsSetMaterialAnim{true};
    /// The move vector that the swarm units follow.
    /* 0x11c */ sead::Vector3f mMoveVec{0.0f, 0.0f, 0.0f};
    /// How long the current move vector is kept. While it is positive, mMoveVec is set to the move
    /// vector computed this frame; otherwise mMoveVec is zero.
    /* 0x128 */ f32 mMoveTimer{};
    /// The range the move timer is re-randomised from when the swarm's move is blocked.
    /* 0x12c */ s32 mMoveTimerMin{};
    /* 0x130 */ s32 mMoveTimerMax{};
};
KSYS_CHECK_SIZE_NX150(SwarmFlyMove, 0x138);

}  // namespace uking::action
