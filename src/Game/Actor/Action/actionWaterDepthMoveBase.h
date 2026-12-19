#pragma once

#include "Game/Actor/actWaterExitReactionState.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::as {
struct ASEvent;
}

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class WaterDepthMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WaterDepthMoveBase, ksys::act::ai::Action)
public:
    explicit WaterDepthMoveBase(const InitArg& arg);
    ~WaterDepthMoveBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Starts an up/down move towards the depth carried by the hold AS event @a event.
    virtual void startUpDownMove(ksys::as::ASEvent* event);
    /// Calculates the depth rate and limits for an up/down move towards @a depth.
    void calcUpDownMoveProfile(f32 depth, f32 offset);
    /// Applies the up/down move to @a cc.
    virtual void calcUpDownMove(ksys::phys::CharacterController* cc);
    /// Applies the water float movement to @a cc.
    virtual void calcWaterFloat(ksys::phys::CharacterController* cc);

    // static_param at offset 0x20
    const float* mInWaterDepth_s{};
    // static_param at offset 0x28
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x30
    const float* mRotReduceRatio_s{};
    // static_param at offset 0x38
    const float* mAccRatio_s{};
    // static_param at offset 0x40
    const float* mWaterFloatRadius_s{};
    // static_param at offset 0x48
    const float* mWaterFloatCycleTime_s{};
    // static_param at offset 0x50
    sead::SafeString mASName_s{};

    // 0x60: the current animation-driven depth rate.
    f32 mDepthRate = 0.0f;
    // 0x64: the depth rate used to accelerate the up/down move.
    f32 mDepthAccel = 0.0f;
    // 0x68: the water surface height below the actor.
    f32 mWaterSurfaceHeight = 0.0f;
    // 0x6c: the depth the move is heading towards.
    f32 mTargetDepth = 0.0f;
    // 0x70: offset applied to the target depth.
    f32 mDepthOffset = 0.0f;
    // 0x74: saves and restores the character controller's motion type.
    ksys::act::CCAccessor mCCAccessor;
    // 0x7c: tracks the progress of the water exit reaction.
    uking::act::WaterExitReactionState mWaterExitReactionState;
};
KSYS_CHECK_SIZE_NX150(WaterDepthMoveBase, 0x88);

}  // namespace uking::action
