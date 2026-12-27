#pragma once

#include <math/seadMatrix.h>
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

    enum class State : s32 {
        Inactive = -1,
        Start = 0,
        Jumping = 1,
        Landing = 2,
    };

    ksys::VFRValue mJumpSpeedVFR{0.0f};
    sead::Matrix33f mRotationMtx;
    sead::Vector3f mFrontDir{0.0f, 0.0f, 0.0f};
    f32 mInitialGravity = 0.0f;
    State mState = State::Inactive;
};
KSYS_CHECK_SIZE_NX150(JumpTo, 0xa0);

}  // namespace uking::action
