#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class LynelTackleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LynelTackleMove, ksys::act::ai::Ai)
public:
    explicit LynelTackleMove(const InitArg& arg);
    ~LynelTackleMove() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool handleMessage_(const ksys::Message& message) override;

    /// Re-enables the collision between the actor and the player and between the actor and
    /// ragdolls (the tackle can knock the player over).
    void enablePlayerAndRagdollContact();
    /// Disables the collision between the actor and the player and between the actor and
    /// ragdolls.
    void disablePlayerAndRagdollContact();

    /// Moves on to the child that runs past the target and finishes the action.
    void changeToPassByChild();

    // static_param at offset 0x38
    const float* mThroughDist_s{};
    // static_param at offset 0x40
    const float* mCloseEndAngle_s{};
    // static_param at offset 0x48
    const float* mCloseEndDist_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58: counts down while the actor is running towards the target; once it has expired the
    // remaining distance is only checked with a nav mesh query.
    ksys::Timer mTimer{};
};
KSYS_CHECK_SIZE_NX150(LynelTackleMove, 0x68);

}  // namespace uking::ai
