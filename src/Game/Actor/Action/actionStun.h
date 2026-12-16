#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class Stun : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(Stun, ksys::act::ai::Action)
public:
    explicit Stun(const InitArg& arg);
    ~Stun() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Computes the knockback direction and speed from the damage the actor last received.
    /// Returns whether there was a hit-impact-force damage to react to.
    bool initKnockbackFromDamage();

    // static_param at offset 0x20
    const int* mTime_s{};
    // static_param at offset 0x28
    const float* mHitImpactForceSmallSwordS_s{};
    // static_param at offset 0x30
    const float* mHitImpactForceLargeSwordS_s{};
    // static_param at offset 0x38
    const float* mHitImpactForceSpearS_s{};

    /// Time left before the actor recovers from being stunned.
    ksys::Timer mTimer{};  // 0x40
    /// Knockback speed, damped while the actor is stunned.
    ksys::VFRValue mSpeed;  // 0x4c
    /// Angular velocity applied while the actor is stunned.
    ksys::VFRVec3f mAngularVelocity;  // 0x58
    /// 0: playing the stun animation, 1: recovering from the stun.
    s32 mState{};  // 0x7c
};
KSYS_CHECK_SIZE_NX150(Stun, 0x80);

}  // namespace uking::action
