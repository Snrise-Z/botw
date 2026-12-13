#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class ViewWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ViewWait, ksys::act::ai::Ai)
public:
    explicit ViewWait(const InitArg& arg);
    ~ViewWait() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

    bool isFinished() const override;
    bool isChangeable() const override;

    /// @returns the position the actor is waiting to look at.
    virtual sead::Vector3f* getTargetPos();
    /// Handles transitions requested by the current child.
    /// @returns whether the child was changed.
    virtual bool handleStateTransition();
    /// Changes to the "待機" (wait) child.
    virtual void changeToWait();
    /// Changes to the "回転" (turn) child.
    virtual void changeToTurn();
    /// @returns whether the actor is facing the target position.
    virtual bool isFacingTarget();
    virtual void addChildParams(ksys::act::ai::InlineParamPack* params);

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mTurnStartAngle_s{};
    // static_param at offset 0x40
    const bool* mCheckOnce_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    // 0x50
    ksys::Timer mTimer;
    // 0x5c
    bool mIsWaitingToTurn{};
};
KSYS_CHECK_SIZE_NX150(ViewWait, 0x60);

}  // namespace uking::ai
