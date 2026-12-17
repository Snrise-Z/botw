#pragma once

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class RemainsWaterBulletAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RemainsWaterBulletAction, ksys::act::ai::Action)
public:
    explicit RemainsWaterBulletAction(const InitArg& arg);
    ~RemainsWaterBulletAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Updates the velocity of the actor towards whatever it is chasing. Implemented by the
    /// derived actions that chase a target.
    virtual void updateChaseVelocity() = 0;
    virtual void updateLifeTimer();
    virtual void updateRotation();

    /// Returns how much of the sign animation is left to play, as a rate in [0, 1].
    f32 calcRemainingASRate();

    // static_param at offset 0x20
    const int* mSignASFrame_s{};
    // static_param at offset 0x28
    const float* mMaxRotSpd_s{};
    // static_param at offset 0x30
    const float* mMinRotSpd_s{};
    // static_param at offset 0x38
    const float* mEndTimer_s{};
    // static_param at offset 0x40
    const bool* mIgnroeWater_s{};
    // static_param at offset 0x48
    const bool* mIgnoreGravity_s{};
    // static_param at offset 0x50
    const bool* mUseParentRevDirRot_s{};
    // static_param at offset 0x58
    sead::SafeString mSignASName_s{};

    // 0x68: set once the sign animation has been started.
    bool mIsSignASStarted{};
    // 0x6c: counts down the time left before the action fails.
    ksys::Timer mTimer;
    // 0x78: the body's water-ignoring flag before it was overridden on enter.
    bool mPrevIgnroeWater{};
    // 0x7c: the body's gravity factor before it was overridden on enter.
    f32 mGravityFactor{1.0f};
};
KSYS_CHECK_SIZE_NX150(RemainsWaterBulletAction, 0x80);

}  // namespace uking::action
