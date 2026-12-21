#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "Game/Actor/Damage/actDefenselessDamageCallback.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::action {

class Thrown : public ActionEx {
    SEAD_RTTI_OVERRIDE(Thrown, ActionEx)
public:
    explicit Thrown(const InitArg& arg);
    ~Thrown() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;

protected:
    void calc_() override;

    /// Emits the "ThrownKey" xlink on @a actor unless it is being thrown by the player, then
    /// applies @a velocity and @a ang_velocity to it.
    virtual void applyThrowVelocity(ksys::act::Actor* actor, sead::Vector3f& velocity,
                                    sead::Vector3f& ang_velocity);

    /// Returns whether the thrown actor has touched the ground or another body.
    bool isLanded() const;

    // static_param at offset 0x20
    const int* mReactionLevel_s{};
    // static_param at offset 0x28
    const bool* mIsForceOnly_s{};
    // static_param at offset 0x30
    const bool* mIsOnImpact_s{};
    // static_param at offset 0x38
    sead::SafeString mAS_s{};
    // static_param at offset 0x48
    sead::SafeString mThrownKey_s{};
    // static_param at offset 0x58
    const sead::Vector3f* mRotSpd_s{};
    // dynamic_param at offset 0x60
    float* mPower_d{};
    // dynamic_param at offset 0x68
    bool* mIsShootByPlayer_d{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetDir_d{};
    // 0x78: callback that makes the actor defenceless while it is being thrown
    uking::act::DefenselessDamageCallback mDamageCallback;
    // 0xa0: set to -1 by the constructor and by enter_; not read by any decompiled function yet
    s32 mDamageReactionLevel = -1;
    // 0xa4: set by enter_ and cleared by the first calc_, which skips the throw update once
    bool mIsSkipThrowUpdate{};
    // 0xa5: set once the throw update is over and the actor starts falling freely
    bool mIsThrowUpdateDone{};
    // 0xa6: set by enter_ when the actor's connected calc parent is the player but the held state
    // does not report a player throw; calc_ then damps the velocity once the actor has landed
    bool mIsHeldByPlayer{};
    // 0xa7: "element enabled" flag of the actor's chemical saved by enter_ and restored by leave_
    bool mWasElementEnabled{};
    // 0xa8: linear damping of the actor's main body saved by enter_ and restored by leave_
    f32 mLinearDamping{};
    // 0xac: angular damping of the actor's main body saved by enter_ and restored by leave_
    f32 mAngularDamping{};
};
KSYS_CHECK_SIZE_NX150(Thrown, 0xb0);

}  // namespace uking::action
