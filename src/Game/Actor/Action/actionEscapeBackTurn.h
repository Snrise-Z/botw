#pragma once

#include <math/seadMatrix.h>

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class EscapeBackTurn : public ActionEx {
    SEAD_RTTI_OVERRIDE(EscapeBackTurn, ActionEx)
public:
    explicit EscapeBackTurn(const InitArg& arg);
    ~EscapeBackTurn() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Turns the actor so that its front faces away from the direction it was moving in and
    /// sets the movement speed accordingly.
    void initTurnDirAndSpeed();

    /// Rotates #mRotationMtx towards the target position, using @a up as the up direction.
    void turnTowardsTarget(const sead::Vector3f& up);

    /// Begins the back turn, keeping @a turn_speed as the rotation speed for its duration.
    void startTurn(s32 turn_speed);

    /// Speed the actor moves at while backing up; decays every frame.
    /* 0x1c */ ksys::VFRValue mSpeedVFR;
    /// Rotation applied to the character controller during the back turn.
    /* 0x28 */ sead::Matrix33f mRotationMtx;
    /// How long the actor has been turning and how fast it turns.
    /* 0x4c */ ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    /// Direction the actor turns in.
    /* 0x58 */ sead::Vector3f mTurnDir{0.0f, 0.0f, 0.0f};

    // dynamic_param at offset 0x68
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTurnDir_d{};
    // static_param at offset 0x78
    const f32* mMoveSpeed_s{};

    /// 0: turning towards the target, 1: turning in the configured direction.
    /* 0x80 */ s32 mState{-1};
};
KSYS_CHECK_SIZE_NX150(EscapeBackTurn, 0x88);

}  // namespace uking::action
