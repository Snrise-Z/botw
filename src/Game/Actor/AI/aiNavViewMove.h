#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class NavViewMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NavViewMove, ksys::act::ai::Ai)
public:
    explicit NavViewMove(const InitArg& arg);
    ~NavViewMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

    /// @returns whether the nav move direction is within the subs angle.
    bool isNavMoveDirWithinSubsAngleMaybe();
    /// Changes to the "回転" child, making the actor turn towards the target position.
    void changeToSpin();

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mSubsAngle_s{};
    // static_param at offset 0x40
    const bool* mCheckOnce_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    // 0x50
    ksys::Timer mTimer;
    // 0x5c
    bool mIsWaitingToTurn{};
};
KSYS_CHECK_SIZE_NX150(NavViewMove, 0x60);

}  // namespace uking::ai
