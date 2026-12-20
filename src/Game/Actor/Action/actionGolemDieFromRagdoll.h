#pragma once

#include <prim/seadSafeString.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class GolemDieFromRagdoll : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GolemDieFromRagdoll, ksys::act::ai::Action)
public:
    explicit GolemDieFromRagdoll(const InitArg& arg);
    ~GolemDieFromRagdoll() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Moves the character controller to the ragdoll bone that serves as the actor's position
    /// base, or freezes that bone when the controller has moved too far away from it.
    void syncCharacterControllerWithRagdollBone();
    /// Blows every ragdoll bone away from the actor and emits the impulse xlink.
    void launchRagdollBoneAndEmitEffect();
    /// Damps the motion of every ragdoll bone that is too far away from the actor, freezing it
    /// when it is farther than the movement limit.
    void limitRagdollBoneMotion();

    // static_param at offset 0x20
    const int* mTime_s{};
    // static_param at offset 0x28
    const float* mRagdollMoveLimitDist_s{};
    // static_param at offset 0x30
    const float* mBlownHeight_s{};
    // static_param at offset 0x38
    const float* mBlownSpeed_s{};
    // static_param at offset 0x40
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x48
    const float* mRotReduceRatio_s{};
    // static_param at offset 0x50: name and material of each ragdoll bone
    uking::act::RagdollBody mRagdollBodies[4];
    // static_param at offset 0xd0
    sead::SafeString mPosBaseRagdollRbName_s{};
    // static_param at offset 0xe0
    sead::SafeString mRagdollControllerKey_s{};
    // static_param at offset 0xf0
    sead::SafeString mXLinkKey_s{};
    // static_param at offset 0x100
    sead::SafeString mImpulseXLinkKey_s{};

    // 0x110: time until the action finishes
    ksys::Timer mTimer;
    // 0x11c: index of the ragdoll blend weight state that was activated on enter
    s32 mBlendWeightStateIdx{-1};
    // 0x120: number of frames that have been calculated so far
    s32 mElapsedFrames{};
};
KSYS_CHECK_SIZE_NX150(GolemDieFromRagdoll, 0x128);

}  // namespace uking::action
