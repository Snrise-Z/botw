#pragma once

#include <prim/seadDelegate.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class DgnObj_DLC_Faucet : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(DgnObj_DLC_Faucet, ksys::act::ai::Ai)
public:
    explicit DgnObj_DLC_Faucet(const InitArg& arg);
    ~DgnObj_DLC_Faucet() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Projects the direction of @a params onto the actor's up axis, or towards the source actor
    /// if it is the player. Registered as an impulse delegate on the actor.
    void adjustFlowDirToActorAxis(uking::act::AttackImpulseParams* params);
    /// Rotates the actor towards one of the allowed orientations using its angular velocity.
    void updateRotationStateByAngularVelocity();
    /// Applies an impulse that damps the actor's tilt.
    void applyTiltDampingImpulse();

    /// The direction the actor is currently aligned with.
    /* 0x38 */ sead::Vector3f mFlowDir = sead::Vector3f::zero;
    /// The actor's up axis, cached on entering.
    /* 0x44 */ sead::Vector3f mUpDir = sead::Vector3f::ey;
    /// Counts down frames until the rotation angle is checked.
    /* 0x50 */ s32 mTiltCheckTimer = 0;
    /* 0x54 */ s32 mRotationState = 0;
    /// Whether the actor has no target body; selects the rotation behaviour in calc_.
    /* 0x58 */ bool mHasNoTgtBody = false;
    /* 0x60 */ sead::Delegate1<DgnObj_DLC_Faucet, uking::act::AttackImpulseParams*>
        mFlowDirAdjustDelegate;
    /* 0x80 */ f32 mTiltImpulseStrength = 0.0f;
    /* 0x84 */ bool mMoveSoundPlayed = false;
};
KSYS_CHECK_SIZE_NX150(DgnObj_DLC_Faucet, 0x88);

}  // namespace uking::ai
