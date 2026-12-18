#pragma once

#include "Game/Actor/Action/actionLevelFlyMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class SwarmLevelFlyMove : public LevelFlyMoveBase {
    SEAD_RTTI_OVERRIDE(SwarmLevelFlyMove, LevelFlyMoveBase)
public:
    explicit SwarmLevelFlyMove(const InitArg& arg);
    ~SwarmLevelFlyMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void updateMoveSpeed(f32 target_speed, ksys::VFRValue* speed, const sead::Vector3f& front_dir,
                         const sead::Vector3f& target_dir) override;

    // static_param at offset 0x138
    const int* mIgnoreSensorTime_s{};
    // static_param at offset 0x140
    const float* mSubAccRateMin_s{};
    // static_param at offset 0x148
    const float* mSubAccRateMax_s{};
    // static_param at offset 0x150
    const float* mMaterialAnimFrame_s{};
    // static_param at offset 0x158
    sead::SafeString mMaterialAnimName_s{};

    /// Time since the action was entered. It is only consulted while the actor is within the
    /// horizontal fin radius of its target or faces it: once it reaches mIgnoreSensorTime_s and the
    /// swarm's move is no longer valid, the action fails.
    /* 0x168 */ ksys::Timer mSensorTimer{};
    /// Whether mMaterialAnimName_s is applied to the swarm units when the action is entered.
    /* 0x174 */ bool mIsSetMaterialAnim{true};
    /// The move vector that the swarm units follow.
    /* 0x178 */ sead::Vector3f mMoveVec{0.0f, 0.0f, 0.0f};
    /// How long the current move vector is kept. While it is positive, mMoveVec is set to the move
    /// vector computed this frame; otherwise mMoveVec is zero.
    /* 0x184 */ f32 mMoveTimer{};
    /// The range the move timer is re-randomised from when the swarm's move is blocked.
    /* 0x188 */ s32 mMoveTimerMin{};
    /* 0x18c */ s32 mMoveTimerMax{};
};
KSYS_CHECK_SIZE_NX150(SwarmLevelFlyMove, 0x190);

}  // namespace uking::action
