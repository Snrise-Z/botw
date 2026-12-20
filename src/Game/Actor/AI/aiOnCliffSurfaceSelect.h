#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class OnCliffSurfaceSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(OnCliffSurfaceSelect, ksys::act::ai::Ai)
public:
    explicit OnCliffSurfaceSelect(const InitArg& arg);
    ~OnCliffSurfaceSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;

    /// Ray casts at the actor's current position to find the surface below the actor's up axis and
    /// moves the actor onto it, or switches to the child that matches the result of the cast.
    /// When @a is_enter is set the actor waits for its placement to be initialised if the cast
    /// did not hit anything; otherwise it falls back to the normal child.
    void snapToCliffSurface(bool is_enter);
    /// Clears the "IsCliffFreeze" tree variable and hands control to the "解凍後" child, which
    /// runs after the frozen actor was thawed.
    void changeToAfterThawChild();
    /// Hands control to the "通常" child, first rebuilding the home matrix upright if the actor's
    /// recorded home orientation is tilted (its up axis differs from the world up axis).
    void changeToNormalChild();

    // map_unit_param at offset 0x38
    const bool* mOnCliff_m{};
    // aitree_variable at offset 0x40
    bool* mIsCliffFreeze_a{};
};
KSYS_CHECK_SIZE_NX150(OnCliffSurfaceSelect, 0x48);

}  // namespace uking::ai
