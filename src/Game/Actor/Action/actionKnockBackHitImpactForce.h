#pragma once

#include <math/seadVector.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {
class DamageManagerBase;
}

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

    /// Writes the direction the damage that hit @a actor came from to @a dir.
    /// The body (0x71001c97dc) has not been decompiled yet; only its signature is known.
    virtual void calcImpactDir(sead::Vector3f* dir, ksys::act::Actor* actor,
                               uking::act::DamageManagerBase* damage_mgr);
    /// Updates the impact direction @a dir when the actor was hit and returns whether the
    /// recorded damage information is still usable.
    /// The body (0x71001c97ec) has not been decompiled yet; only its signature is known.
    virtual bool updateImpactDirOnHitMaybe(sead::Vector3f* dir,
                                           uking::act::DamageManagerBase* damage_mgr);
    /// Called when the impact direction is updated by the damage manager.
    virtual void onImpactUpdated() {}
    /// Applies the impact velocity that was computed by calc_ to the actor's body.
    /// The body (0x71001c96b0) has not been decompiled yet; only its signature is known.
    virtual void applyImpactVelocity();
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
