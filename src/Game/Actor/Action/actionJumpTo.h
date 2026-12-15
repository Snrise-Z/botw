#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class JumpTo : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(JumpTo, ksys::act::ai::Action)
public:
    explicit JumpTo(const InitArg& arg);
    ~JumpTo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void playStartAS() = 0;
    virtual void playJumpingAS() = 0;
    virtual void playEndAS() = 0;
    virtual bool hasStartAS();
    virtual bool hasJumpingAS();
    virtual bool hasEndAS();
    virtual void updateMoveVelocity();
    virtual void rotateToJumpDir();
    virtual void applyPosReduceRatio();
    virtual void applyRotReduceRatio();
    virtual void startJump();
    virtual void onLand();
    virtual const sead::Vector3f& getTargetPosOffset();

    /// @return whether the water depth is at least the InWaterDepth static parameter.
    bool isWaterDepthOverParam();

    // static_param at offset 0x20
    const float* mMaxSpeed_s{};
    // static_param at offset 0x28
    const float* mJumpHeight_s{};
    // static_param at offset 0x30
    const float* mJumpGravity_s{};
    // static_param at offset 0x38
    const float* mPosReduceRatioOnGround_s{};
    // static_param at offset 0x40
    const float* mRotReduceRatioOnGround_s{};
    // static_param at offset 0x48
    const float* mInWaterDepth_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};

    // 0x58
    ksys::VFRValue mJumpSpeedVFR{0.0f};
    // 0x64: jump state used by the functions that are not decompiled yet
    u8 _64[0x88 - 0x64];
    // 0x88
    sead::Vector3f mFrontDir{0.0f, 0.0f, 0.0f};
    // 0x94
    f32 _94{};
    // 0x98
    s32 mState{-1};
};

}  // namespace uking::action
