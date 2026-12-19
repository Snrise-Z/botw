#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class WillBallBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WillBallBase, ksys::act::ai::Action)
public:
    explicit WillBallBase(const InitArg& arg);
    ~WillBallBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mMaxSpeed_s{};
    // static_param at offset 0x28
    const float* mRotSpeed_s{};
    // static_param at offset 0x30
    const float* mReachRange_s{};
    // static_param at offset 0x38
    const float* mTiredAngle_s{};
    // static_param at offset 0x40
    const float* mRotBaseRatio_s{};
    // static_param at offset 0x48
    const float* mAccel_s{};
    // static_param at offset 0x50
    const bool* mIsIgnoreLastSpRot_s{};
    // static_param at offset 0x58
    const bool* mIsAddAABBHeight_s{};
    // static_param at offset 0x60
    const bool* mIsGround_s{};
    // dynamic_param at offset 0x68
    sead::Vector3f* mTargetPos_d{};

    // 0x70: offset subtracted from the target position.
    sead::Vector3f mTargetPosOffset;
    // 0x7c: the ball's time-scaled rotation speed.
    ksys::VFRValue mRotSpeedVFRValue;
    // 0x88: the ball's current speed.
    f32 mSpeed = 1.0f;
    // 0x8c: the height offset of the target position.
    f32 mTargetPosOffsetY = 0.0f;
    // 0x90
    bool mIsEntered = true;
    // 0x91
    bool mIsFinished = false;
    // 0x92
    u8 _92[6];
};
KSYS_CHECK_SIZE_NX150(WillBallBase, 0x98);

}  // namespace uking::action
