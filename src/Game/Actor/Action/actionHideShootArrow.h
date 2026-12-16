#pragma once

#include "Game/Actor/Action/actionShootArrow.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class HideShootArrow : public ShootArrow {
    SEAD_RTTI_OVERRIDE(HideShootArrow, ShootArrow)
public:
    explicit HideShootArrow(const InitArg& arg);
    ~HideShootArrow() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// This action never plays the animation sequence for shooting an arrow.
    void playShootAS() override;

protected:
    void calc_() override;

    // static_param at offset 0xb0
    sead::SafeString mShootStartASName_s{};
    // static_param at offset 0xc0
    sead::SafeString mShootASName_s{};
    // static_param at offset 0xd0
    sead::SafeString mShootEndASName_s{};
    // static_param at offset 0xe0
    const int* mLoopTime_s{};
    // 0xe8: -1 until enter_, 0 while the shoot-start AS is playing, 1 while the bow is held for
    // mLoopTime_s, 2 once the arrow can be shot
    s8 mState{-1};
    // 0xec: counts down from mLoopTime_s while the bow is held
    ksys::Timer mTimer{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(HideShootArrow, 0xf8);

}  // namespace uking::action
