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

    /// Writes the direction from the actor to the target position into @a dir, and the horizontal
    /// distance to the target into @a dist and the ratio of that distance to the distance at which
    /// the action was entered into @a ratio.
    virtual void calcMoveDir(sead::Vector3f& dir, f32& dist, f32& ratio);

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

    // 0x70: the actor's position when the action was entered.
    sead::Vector3f mEntryPos;
    // 0x7c: the ball's speed, accumulated from Accel and capped by MaxSpeed.
    ksys::VFRValue mSpeedVFRValue;
    // 0x88: the gravity factor saved on enter and restored on leave.
    f32 mSavedGravityFactor = 1.0f;
    // 0x8c: the height offset of the target position.
    f32 mTargetPosOffsetY = 0.0f;
    // 0x90: sign of the actor's vertical velocity when the action was entered.
    s8 mEnteredVerticalDir = 1;
    // 0x91
    bool mIsFinished = false;
    // 0x92
    u8 _92[6];
};
KSYS_CHECK_SIZE_NX150(WillBallBase, 0x98);

}  // namespace uking::action
