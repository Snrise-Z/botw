#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class AddSwarmMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AddSwarmMove, ksys::act::ai::Ai)
public:
    explicit AddSwarmMove(const InitArg& arg);
    ~AddSwarmMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mIgnoreSensorTime_s{};
    // static_param at offset 0x40
    const float* mSubSpeed_s{};
    // static_param at offset 0x48
    const float* mSubAccRateMin_s{};
    // static_param at offset 0x50
    const float* mSubAccRateMax_s{};
    // static_param at offset 0x58
    const bool* mIsEndBySensor_s{};
    // static_param at offset 0x60
    sead::SafeString mAnimName_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};

    /// Set when the move ended because the swarm's sensor was triggered.
    /* 0x78 */ bool mEndBySensor{};
    /// Time since the AI was entered; the swarm's sensor is ignored until it reaches
    /// mIgnoreSensorTime_s.
    /* 0x7c */ ksys::Timer mSensorTimer{};
    /// The move vector that the swarm units follow.
    /* 0x88 */ sead::Vector3f mMoveVec{0.0f, 0.0f, 0.0f};
    /// How long the current move vector is kept; while it is positive, mMoveVec is refreshed.
    /* 0x94 */ f32 mMoveTimer{};
    /// The range the move timer is re-randomised from when the swarm's move is blocked.
    /* 0x98 */ s32 mMoveTimerMin{};
    /* 0x9c */ s32 mMoveTimerMax{};
};
KSYS_CHECK_SIZE_NX150(AddSwarmMove, 0xa0);

}  // namespace uking::ai
