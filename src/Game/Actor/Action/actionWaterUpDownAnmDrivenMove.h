#pragma once

#include "Game/Actor/actWaterExitReactionState.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class WaterUpDownAnmDrivenMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WaterUpDownAnmDrivenMove, ksys::act::ai::Action)
public:
    explicit WaterUpDownAnmDrivenMove(const InitArg& arg);
    ~WaterUpDownAnmDrivenMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Reduces the actor's angular velocity by the rotation reduce ratio.
    virtual void updateRotation(ksys::phys::CharacterController* cc);

    /// Casts a ray downwards from the actor and returns the height of the water surface it hits,
    /// or the bottom of the ray if nothing was hit.
    f32 getWaterSurfaceHeightBelow();

    // static_param at offset 0x20
    const float* mInWaterDepth_s{};
    // static_param at offset 0x28
    const float* mTargetDepth_s{};
    // static_param at offset 0x30
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x38
    const float* mRotReduceRatio_s{};
    // static_param at offset 0x40
    sead::SafeString mASName_s{};

    // 0x50: scales the animation-driven vertical movement.
    f32 mDepthRate = 1.0f;
    // 0x54: saves and restores the character controller's motion type.
    ksys::act::CCAccessor mCCAccessor;
    // 0x5c: tracks the progress of the water exit reaction.
    uking::act::WaterExitReactionState mWaterExitReactionState;
};
KSYS_CHECK_SIZE_NX150(WaterUpDownAnmDrivenMove, 0x68);

}  // namespace uking::action
