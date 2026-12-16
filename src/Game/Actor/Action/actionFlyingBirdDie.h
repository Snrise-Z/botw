#pragma once

#include "Game/Actor/Action/actionFlyingActorDamageBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class FlyingBirdDie : public FlyingActorDamageBase {
    SEAD_RTTI_OVERRIDE(FlyingBirdDie, FlyingActorDamageBase)
public:
    explicit FlyingBirdDie(const InitArg& arg);
    ~FlyingBirdDie() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void onFallStart() override;
    bool isOnGround() override;

protected:
    void calc_() override;

    // static_param at offset 0xf8
    const float* mEnableHitGroundCheckTimer_s{};
    // static_param at offset 0x100
    const bool* mIsChangeStateFallOnce_s{};
    /// Counts down before the actor may be considered to be on the ground again.
    /* 0x108 */ ksys::Timer mHitGroundCheckTimer;
    /* 0x114 */ bool mIsChangeStateFallOnce = false;
};
KSYS_CHECK_SIZE_NX150(FlyingBirdDie, 0x118);

}  // namespace uking::action
