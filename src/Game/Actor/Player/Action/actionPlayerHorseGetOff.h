#pragma once

#include "Game/Actor/Player/Action/actionPlayerAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class PlayerHorseGetOff : public PlayerAction {
    SEAD_RTTI_OVERRIDE(PlayerHorseGetOff, PlayerAction)
public:
    explicit PlayerHorseGetOff(const InitArg& arg);

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mSideFallSpeed_s{};
    /// Number of frames the action has been running; the animation-driven movement is only set up
    /// once it reaches 2, i.e. after the first two frames.
    s32 mFrameCounter = 0;  // 0x28
};

}  // namespace uking::action
