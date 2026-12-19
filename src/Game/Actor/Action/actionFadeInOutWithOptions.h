#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class FadeInOutWithOptions : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FadeInOutWithOptions, ksys::act::ai::Action)
public:
    explicit FadeInOutWithOptions(const InitArg& arg);
    ~FadeInOutWithOptions() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mFadeType_s{};
    // static_param at offset 0x28
    const float* mFadeStartFrame_s{};
    // static_param at offset 0x30
    const float* mFadeFinishFrame_s{};
    // static_param at offset 0x38
    const bool* mToggleAttention_s{};
    // static_param at offset 0x40
    const bool* mToggleAwareness_s{};
    // static_param at offset 0x48
    const bool* mToggleEffects_s{};
    // static_param at offset 0x50
    const bool* mToggleCollision_s{};
    // static_param at offset 0x58
    const bool* mToggleHorseOptions_s{};

    /// The model opacity that is currently applied.
    /* 0x60 */ f32 mOpacity = -1.0f;
    /// The amount of progress made per frame; the reciprocal of the fade duration.
    /* 0x64 */ f32 mFadeRate = 0.0f;
    /// Fade start frame; the actor is idle until the elapsed frame count reaches this value.
    /* 0x68 */ f32 mStartFrame = 0.0f;
    /// Fade finish frame; the fade is complete once the elapsed frame count reaches this value.
    /* 0x6c */ f32 mFinishFrame = 0.0f;
    /// The number of frames the action has been active for.
    /* 0x70 */ f32 mElapsedFrame = 0.0f;
    /// State of the action: 1 = waiting for the fade to start, 2 = fading, 3 = finished.
    /* 0x74 */ s32 mState = 1;
};
KSYS_CHECK_SIZE_NX150(FadeInOutWithOptions, 0x78);

}  // namespace uking::action
