#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class JumpMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(JumpMove, ksys::act::ai::Action)
public:
    explicit JumpMove(const InitArg& arg);
    ~JumpMove() override;

    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mPreJumpWait_s{};
    // static_param at offset 0x28
    const float* mMaxMoveSpeed_s{};
    // static_param at offset 0x30
    const float* mMinMoveSpeed_s{};
    // static_param at offset 0x38
    const float* mRandAngleLimit_s{};
    // static_param at offset 0x40
    const float* mJumpHeight_s{};
    // static_param at offset 0x48
    sead::SafeString mASKey_s{};

    /* 0x58 */ ksys::Timer mPreJumpTimer;
    /* 0x64 */ sead::Vector3f mLandingPos;
    /* 0x70 */ sead::Vector3f mJumpDir;
    /* 0x7c */ f32 mMoveSpeed{};
    /* 0x80 */ f32 mJumpHeight{};
    /* 0x84 */ s32 mGroundedFramesAfterJump{};
    /* 0x88 */ bool mJumpRequested{};
    /* 0x89 */ bool mWaitingForLanding{};
    /* 0x8a */ bool mLanded{};
};
KSYS_CHECK_SIZE_NX150(JumpMove, 0x90);

}  // namespace uking::action
