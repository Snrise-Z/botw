#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class ViewMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ViewMove, ksys::act::ai::Ai)
public:
    explicit ViewMove(const InitArg& arg);
    ~ViewMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

    /// @returns the position the actor is moving towards.
    virtual sead::Vector3f* getTargetPos();
    /// Changes to the "移動" (move) child, making it move to the target position.
    virtual void changeToMove();
    /// Changes to the "回転" (turn) child, making it turn towards the target position.
    virtual void changeToTurn();
    /// @returns whether the actor is facing the target position.
    virtual bool isFacingTarget();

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
KSYS_CHECK_SIZE_NX150(ViewMove, 0x60);

}  // namespace uking::ai
