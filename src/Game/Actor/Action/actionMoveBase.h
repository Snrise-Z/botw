#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class MoveBase : public ActionEx {
    SEAD_RTTI_OVERRIDE(MoveBase, ActionEx)
public:
    explicit MoveBase(const InitArg& arg);
    ~MoveBase() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Writes the direction the actor moves in to @a out.
    virtual void getMoveDir(sead::Vector3f* out);
    /// Called when the actor has reached its target position.
    virtual void onReachTarget();
    /// Returns the distance at which the actor starts checking for obstacles.
    virtual f32 getObstacleCheckDist();
    virtual void rotateToMoveDir(ksys::phys::CharacterController* controller,
                                 const sead::Vector3f& dir);

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const int* mWallHitLimitTime_s{};
    // static_param at offset 0x30
    const int* mMoveAngCliffLimitTime_s{};
    // static_param at offset 0x38
    const float* mSpeed_s{};
    // static_param at offset 0x40
    const float* mRotSpd_s{};
    // static_param at offset 0x48
    const float* mFinRadius_s{};
    // static_param at offset 0x50
    const float* mFinRotate_s{};
    // static_param at offset 0x58
    const float* mBaseRotRatio_s{};
    // static_param at offset 0x60
    const float* mAccRatio_s{};
    // static_param at offset 0x68
    const float* mJumpUpSpeedReduceRatio_s{};
    // static_param at offset 0x70
    const bool* mFollowGround_s{};
    // static_param at offset 0x78
    const bool* mIgnoreLastCurve_s{};
    // static_param at offset 0x80
    const bool* mIgnoreDecelerationFrontCliff_s{};
    // static_param at offset 0x88
    const bool* mIgnoreMoveDirCoHit_s{};
    // dynamic_param at offset 0x90
    sead::Vector3f* mTargetPos_d{};

    /* 0x98 */ f32 mMoveSpeed{};
    /* 0x9c */ ksys::Timer mBlockedTimer{0.0f, 0.0f, 1.0f};
    /* 0xa8 */ sead::Matrix33f mRotationMtx;
    /* 0xcc */ sead::Vector3f mTargetDir;
    /* 0xd8 */ f32 mRotationSpeed{};

private:
    void updateSpeed(f32* speed, f32 current_speed, f32 finish_dist, f32 distance, f32 angle,
                     bool cliff_ahead, bool facing_wall);
};
KSYS_CHECK_SIZE_NX150(MoveBase, 0xe0);

}  // namespace uking::action
