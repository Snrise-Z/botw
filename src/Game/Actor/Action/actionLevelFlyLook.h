#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class LevelFlyLook : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LevelFlyLook, ksys::act::ai::Action)
public:
    explicit LevelFlyLook(const InitArg& arg);
    ~LevelFlyLook() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns the height the action tries to keep the actor at.
    virtual f32 getTargetHeight();
    /// Returns whether @a height, the actor's current height, has reached the target height.
    virtual bool isTargetHeightReached(f32 height);

    // static_param at offset 0x20
    const float* mHeight_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mRotSpeed_s{};
    // static_param at offset 0x38
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x40
    const float* mRotRatio_s{};
    // static_param at offset 0x48
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};

    /* 0x60 */ f32 mVerticalSpeed{};
    /* 0x64 */ f32 mRotationSpeed{};
    /* 0x68 */ sead::Matrix33f mRotation;
    /* 0x8c */ sead::Vector3f mStartPos{0.0f, 0.0f, 0.0f};
    /* 0x98 */ ksys::Timer mStuckTimer{};
    /* 0xa4 */ f32 mLastHeight{};
};
KSYS_CHECK_SIZE_NX150(LevelFlyLook, 0xa8);

}  // namespace uking::action
