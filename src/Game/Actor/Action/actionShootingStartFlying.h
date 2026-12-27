#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::action {

class ShootingStartFlying : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ShootingStartFlying, ksys::act::ai::Action)
public:
    explicit ShootingStartFlying(const InitArg& arg);
    ~ShootingStartFlying() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool isActorOnScreen();

    // static_param at offset 0x20
    const float* mInitialVelocityMax_s{};
    // static_param at offset 0x28
    const float* mInitialVelocityMin_s{};
    // static_param at offset 0x30
    const float* mInitialAngleRange_s{};
    // static_param at offset 0x38
    const float* mLookSuccessRate_s{};
    // static_param at offset 0x40
    const float* mMaxWaterDepth_s{};
    // static_param at offset 0x48
    const float* mGravity_s{};

    /* 0x50 */ eft::Effect mTailEffect;
    /* 0x70 */ f32 mOnScreenTime{};
    /* 0x74 */ f32 mTotalTime{};
    /* 0x78 */ f32 mZeroVelocityTime{};
};
KSYS_CHECK_SIZE_NX150(ShootingStartFlying, 0x80);

}  // namespace uking::action
