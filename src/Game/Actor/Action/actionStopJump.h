#pragma once

#include "Game/Actor/Action/actionStopBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class StopJump : public StopBase {
    SEAD_RTTI_OVERRIDE(StopJump, StopBase)
public:
    explicit StopJump(const InitArg& arg);
    ~StopJump() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;

protected:
    void calc_() override;

    enum class State : s32 {
        /// Waiting for the actor to touch the ground before the jump is started.
        Ground = 0,
        /// The jump loop animation is playing while the actor is airborne.
        JumpLoop = 1,
        /// The landing animation is playing.
        Landing = 2,
    };

    // static_param at offset 0x30
    const float* mJumpHeight_s{};
    // static_param at offset 0x38
    sead::SafeString mJumpLoopAS_s{};
    // static_param at offset 0x48
    sead::SafeString mLandingAS_s{};
    // 0x58
    State mState{};
};
KSYS_CHECK_SIZE_NX150(StopJump, 0x60);

}  // namespace uking::action
