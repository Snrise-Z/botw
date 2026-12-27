#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class BirdEscape : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BirdEscape, ksys::act::ai::Action)
public:
    explicit BirdEscape(const InitArg& arg);
    ~BirdEscape() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mMoveSpeedMax_s{};
    // static_param at offset 0x28
    const float* mMoveSpeedMin_s{};
    // static_param at offset 0x30
    const float* mTurnSpeed_s{};
    // static_param at offset 0x38
    const float* mInterpolateFrameForMaxSpeed_s{};
    // static_param at offset 0x40
    const float* mTargetEscapeWidthMax_s{};
    // static_param at offset 0x48
    const float* mTargetEscapeWidthMin_s{};
    // static_param at offset 0x50
    const float* mTargetHeightMax_s{};
    // static_param at offset 0x58
    const float* mTargetHeightMin_s{};
    // static_param at offset 0x60
    const float* mTargetTurnAngle_s{};
    // static_param at offset 0x68
    const float* mContinueEscapeDistanceXZ_s{};
    // static_param at offset 0x70
    const float* mAdditionalWidth_s{};
    // static_param at offset 0x78
    const float* mTargetUpperAngle_s{};
    // static_param at offset 0x80
    const float* mStartReduceHeightRate_s{};

    /* 0x88 */ ksys::act::CCAccessor mCCAccessor;
    /* 0x90 */ sead::Vector3f mStartPos;
    /* 0x9c */ sead::Vector3f mStartDir;
    /* 0xa8 */ sead::Vector3f mLateralDir;
    /* 0xb4 */ sead::Vector3f mTargetDir;
    /* 0xc0 */ f32 mTargetHeight{};
    /* 0xc4 */ f32 mEscapeWidth{};
    /* 0xc8 */ f32 mTargetSpeed{};
    /* 0xcc */ ksys::VFRValue mSpeed{0.0f};
    /* 0xd8 */ ksys::VFRValue mTurnSpeed;
    /* 0xe4 */ ksys::Timer mGroundHitDelay;
    /* 0xf0 */ ksys::Timer mTakeoffTimer;
    /* 0xfc */ f32 mTakeoffDuration = 1.0f;
    /* 0x100 */ f32 mPitchLimit{};
    /* 0x104 */ bool mEaseTakeoff{};
};
KSYS_CHECK_SIZE_NX150(BirdEscape, 0x108);

}  // namespace uking::action
