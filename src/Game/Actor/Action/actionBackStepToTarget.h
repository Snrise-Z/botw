#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class BackStepToTarget : public ActionEx {
    SEAD_RTTI_OVERRIDE(BackStepToTarget, ActionEx)
public:
    explicit BackStepToTarget(const InitArg& arg);
    ~BackStepToTarget() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Rotates the actor towards its target.
    virtual void rotateToTarget();
    /// Writes the direction towards the target in the plane perpendicular to @a up.
    virtual void getDirToTarget(sead::Vector3f* out, const sead::Vector3f& up);
    virtual void playStartAS();
    virtual void playLoopAS();
    virtual void playPreLandAS();
    virtual void playEndAS();
    /// Moves the actor's character controller in the direction of #mMoveDir at #mMoveSpeed.
    virtual void updateMoveVelocity();
    /// Damps the actor's linear velocity by the configured ratio.
    virtual void applyStopSpeedRatio();
    /// Damps the actor's angular velocity by the configured ratio.
    virtual void applyStopRotSpeedRatio();
    /// Writes the speed of the jump towards the target to @a out_speed and its direction to
    /// @a out_dir.
    virtual void calcJumpVelocity(f32* out_speed, sead::Vector3f* out_dir);
    virtual f32 getJumpHeight();

    void rotateCharacterControllerTowardsReversedDir();

    // static_param at offset 0x20
    const float* mStopSpeedRatio_s{};
    // static_param at offset 0x28
    const float* mStopRotSpeedRatio_s{};
    // static_param at offset 0x30
    const float* mJumpGravity_s{};
    // static_param at offset 0x38
    const float* mJumpHeight_s{};
    // static_param at offset 0x40
    const float* mRotRatio_s{};
    // static_param at offset 0x48
    const bool* mCheckRotEvent_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};

    enum class State : s8 { Inactive = -1, Start, Jump, PreLand, End };

    /* 0x58 */ f32 mMoveSpeed{};
    /* 0x5c */ sead::Matrix33f mRotation;
    /* 0x80 */ act::IgnoreSmallHitDamageCallback mDamageCallback;
    /* 0xa8 */ sead::Vector3f mMoveDir{0.0f, 0.0f, 0.0f};
    /* 0xb4 */ f32 mSavedGravity{};
    /* 0xb8 */ f32 mSavedJumpHeight{};
    /* 0xbc */ State mState = State::Inactive;

private:
    bool isNearGroundWhileFalling();
};
KSYS_CHECK_SIZE_NX150(BackStepToTarget, 0xc0);

}  // namespace uking::action
