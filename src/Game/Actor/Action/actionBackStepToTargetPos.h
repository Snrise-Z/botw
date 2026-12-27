#pragma once

#include "Game/Actor/Action/actionBackStepToTarget.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BackStepToTargetPos : public BackStepToTarget {
    SEAD_RTTI_OVERRIDE(BackStepToTargetPos, BackStepToTarget)
public:
    explicit BackStepToTargetPos(const InitArg& arg);
    ~BackStepToTargetPos() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void getDirToTarget(sead::Vector3f* out, const sead::Vector3f& up) override;
    void playStartAS() override;
    void playLoopAS() override;
    void playPreLandAS() override;
    void playEndAS() override;
    void calcJumpVelocity(f32* out_speed, sead::Vector3f* out_dir) override;
    f32 getJumpHeight() override;

    // static_param at offset 0xc0
    const bool* mIsJumpHeightFromHigherPos_s{};
    // static_param at offset 0xc8
    sead::SafeString mStartAS_s{};
    // static_param at offset 0xd8
    sead::SafeString mLoopAS_s{};
    // static_param at offset 0xe8
    sead::SafeString mPreLandAS_s{};
    // static_param at offset 0xf8
    sead::SafeString mEndAS_s{};

    /* 0x108 */ sead::Vector3f mStartPos{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(BackStepToTargetPos, 0x118);

}  // namespace uking::action
