#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AppearGameOver : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AppearGameOver, ksys::act::ai::Action)
public:
    explicit AppearGameOver(const InitArg& arg);
    ~AppearGameOver() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mDelay_d{};
    /// Counts down the delay before the game over screen is opened; only used while the screen
    /// manager or the game over screen itself is unavailable.
    f32 mDelayTimer{};  // 0x28
    /// Whether appearGameOver_() has been called for the current game over screen.
    bool mHasAppeared{};  // 0x2c
};
KSYS_CHECK_SIZE_NX150(AppearGameOver, 0x30);

}  // namespace uking::action
