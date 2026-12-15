#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class KnockBackHitImpactForce : public ActionEx {
    SEAD_RTTI_OVERRIDE(KnockBackHitImpactForce, ActionEx)
public:
    explicit KnockBackHitImpactForce(const InitArg& arg);
    ~KnockBackHitImpactForce() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Called when the impact direction is updated by the damage manager.
    virtual void onImpactUpdated() {}
    /// Whether the impact should be cancelled while time is slowed down.
    virtual bool isCancelledBySlowTime() { return true; }
    virtual bool isImpactFinished() { return isFinishedAS(0, 0); }

    // static_param at offset 0x20
    const float* mVelReduce_s{};
    // static_param at offset 0x28
    const float* mHighSpeedY_s{};
    // static_param at offset 0x30
    const float* mVelReduceY_s{};
    // static_param at offset 0x38
    const float* mHitImpactForceSmallSwordS_s{};
    // static_param at offset 0x40
    const float* mHitImpactForceSmallSwordL_s{};
    // static_param at offset 0x48
    const float* mHitImpactForceLargeSwordS_s{};
    // static_param at offset 0x50
    const float* mHitImpactForceLargeSwordL_s{};
    // static_param at offset 0x58
    const float* mHitImpactForceSpearS_s{};
    // static_param at offset 0x60
    const float* mHitImpactForceSpearL_s{};
    // 0x68: impact velocity, kept in sync with prev_value so the first frame has no delta
    ksys::VFRVec3f mVelocity;
    // 0x8c: still-unnamed runtime state
    u32 _8c{};
};

}  // namespace uking::action
