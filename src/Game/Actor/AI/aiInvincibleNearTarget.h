#pragma once

#include "Game/Actor/AI/aiInvincibleNearTargetBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class InvincibleNearTarget : public InvincibleNearTargetBase {
    SEAD_RTTI_OVERRIDE(InvincibleNearTarget, InvincibleNearTargetBase)
public:
    explicit InvincibleNearTarget(const InitArg& arg);
    ~InvincibleNearTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool shouldStartFastGuard(f32 distance) override;
    bool shouldEnd(f32 distance) override;
    bool isInvincibleOnGuardStart() override;

    /// Returns whether the guard should end: for non-player targets this is the same condition as
    /// the base class uses, while a player target additionally has to stop aiming at the actor.
    virtual bool shouldEndGuard(f32 distance);

    // static_param at offset 0x88
    const int* mGuardEndTime_s{};
    // static_param at offset 0x90
    const float* mGuardStartAngle_s{};
    // static_param at offset 0x98
    const float* mGuardEndAngle_s{};
    // 0xa0
    f32 mGuardTimer = 0.0f;
    // 0xa4
    s32 mGuardTimeMin = 0;
    // 0xa8
    s32 mGuardTimeMax = 0;
};
KSYS_CHECK_SIZE_NX150(InvincibleNearTarget, 0xb0);

}  // namespace uking::ai
