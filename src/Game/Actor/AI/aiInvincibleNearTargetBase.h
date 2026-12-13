#pragma once

#include "Game/Actor/Damage/actAllNoDamageDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class InvincibleNearTargetBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(InvincibleNearTargetBase, ksys::act::ai::Ai)
public:
    explicit InvincibleNearTargetBase(const InitArg& arg);
    ~InvincibleNearTargetBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    bool isChangeable() const override;
    void loadParams_() override;

protected:
    /// @returns the distance between the actor and the current target position.
    f32 getDistanceToTarget();

    /// @returns whether the actor should enter the guard-start state.
    virtual bool shouldStartGuard(f32 distance);
    /// @returns whether the actor should enter the fast guard-start state.
    virtual bool shouldStartFastGuard(f32 distance);
    /// @returns whether the actor should leave the guard-wait state.
    virtual bool shouldEnd(f32 distance);
    /// Adds or removes the no-damage callback depending on \p enable.
    virtual void setInvincible(bool enable);
    /// @returns whether the actor is invincible when it starts guarding.
    virtual bool isInvincibleOnGuardStart();

    void changeToGuardStart();
    void changeToFastGuardStartChild();

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mBaseDist_s{};
    // static_param at offset 0x48
    const float* mGuardStartDist_s{};
    // static_param at offset 0x50
    const float* mGuardEndDist_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // 0x60
    uking::act::AllNoDamageDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(InvincibleNearTargetBase, 0x88);

}  // namespace uking::ai
