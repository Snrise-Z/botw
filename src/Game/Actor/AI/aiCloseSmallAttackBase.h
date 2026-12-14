#pragma once

#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Base class for AIs that step toward the target and perform a small attack once it is close.
class CloseSmallAttackBase : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CloseSmallAttackBase, ksys::act::ai::Ai)
public:
    explicit CloseSmallAttackBase(const InitArg& arg);
    ~CloseSmallAttackBase() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    bool isFinished() const override;
    bool isChangeable() const override;
    void loadParams_() override;

protected:
    /// @returns the name of the child action that steps toward the target.
    virtual const char* getStepActionName() const = 0;
    /// @returns the name of the child action that performs the small attack.
    virtual const char* getSmallAttackActionName() const = 0;
    /// Unknown empty virtual; it is never called by the decompiled code.
    virtual void m36();

    // static_param at offset 0x38
    const float* mCloseRadius_s{};
    // static_param at offset 0x40
    const int* mWeaponIdx_s{};
    // static_param at offset 0x48
    const bool* mIsIgnoreSmallHit_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58
    uking::act::IgnoreSmallHitDamageCallback mDamageCallback;
    // 0x80
    bool mIsSmallAttack{};
};
KSYS_CHECK_SIZE_NX150(CloseSmallAttackBase, 0x88);

}  // namespace uking::ai
