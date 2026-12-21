#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HiddenOctarockFindPlayer : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HiddenOctarockFindPlayer, ksys::act::ai::Ai)
public:
    explicit HiddenOctarockFindPlayer(const InitArg& arg);
    ~HiddenOctarockFindPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Returns whether the target is farther than the weapon and far distances and is not visible.
    bool isTargetFarAndHidden();

    /// Changes to the "approach" child, re-randomising the notice delay first.
    void changeToApproach();

    /// Changes to the "notice" child and shows the notice UI.
    void changeToNoticeChild();

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const int* mLostTimer_s{};
    // static_param at offset 0x48
    const float* mFarDist_s{};
    // static_param at offset 0x50
    const float* mActorRadius_s{};
    // static_param at offset 0x58
    const float* mLostDistOffset_s{};
    // static_param at offset 0x60
    const float* mNoticeDelayTime_s{};

    /// Counts down while the target stays within the lost distance; reset while it is close.
    // 0x68
    f32 mLostTimer{};
    // 0x6c
    s32 mLostTimerMin{};
    // 0x70
    s32 mLostTimerMax{};
    /// Delay before the actor notices the target again; reset when changing to the approach child.
    // 0x74
    f32 mNoticeDelay{};
    // 0x78
    s32 mNoticeDelayMin{};
    // 0x7c
    s32 mNoticeDelayMax{};
};
KSYS_CHECK_SIZE_NX150(HiddenOctarockFindPlayer, 0x80);

}  // namespace uking::ai
