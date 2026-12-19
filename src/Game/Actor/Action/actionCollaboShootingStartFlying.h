#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/World/worldShootingStar.h"

namespace uking::action {

class CollaboShootingStartFlying : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(CollaboShootingStartFlying, ksys::act::ai::Action)
public:
    explicit CollaboShootingStartFlying(const InitArg& arg);
    ~CollaboShootingStartFlying() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the actor is inside the view frustum of the current camera.
    bool isActorOnScreen();

    // static_param at offset 0x20
    const float* mInitialVelocityMax_s{};
    // static_param at offset 0x28
    const float* mInitialVelocityMin_s{};
    // static_param at offset 0x30
    const float* mLookSuccessRate_s{};
    // aitree_variable at offset 0x38
    sead::SafeString* mCollaboShootingStarId_a{};

    /// Key that identifies the shooting star this actor is associated with.  // 0x40
    ksys::world::ShootingStarKey mShootingStarKey;
    /// Tail effect that is emitted while the actor is flying towards the star.  // 0x58
    eft::Effect mTailEffect;
    /// Time the actor was on screen.  // 0x78
    f32 mOnScreenTime{};
    /// Time the actor has been flying.  // 0x7c
    f32 mTotalTime{};
    /// Time the actor has been stuck with a zero velocity.  // 0x80
    f32 mZeroVelocityTime{};
    /// Velocity that was picked for this actor when it entered the action.  // 0x84
    f32 mInitialVelocity{};
};
KSYS_CHECK_SIZE_NX150(CollaboShootingStartFlying, 0x88);

}  // namespace uking::action
