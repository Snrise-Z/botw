#pragma once

#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseEatAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HorseEatAction, ksys::act::ai::Action)
public:
    explicit HorseEatAction(const InitArg& arg);
    ~HorseEatAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Bit indices into mFlags.
    SEAD_ENUM(Flag,
              /// Set on enter so that the AS-finish check is skipped on the entry frame, while
              /// the animation the action requested is still starting up.
              ASRequested,
              /// Set once the horse has finished eating the actor.
              EatFinished)

    // static_param at offset 0x20
    const float* mTargetDirToStickX_s{};
    // static_param at offset 0x28
    const float* mTargetDistOffset_s{};
    // static_param at offset 0x30
    const float* mTargetDistToStickY_s{};
    // static_param at offset 0x38
    const float* mMaxStickXForEat_s{};
    // static_param at offset 0x40
    const float* mMaxStickYForEat_s{};
    // static_param at offset 0x48
    const float* mDelayFrames_s{};
    // dynamic_param at offset 0x50
    ksys::act::BaseProcLink* mTargetActor_d{};
    /// Progress flags of the eat sequence. Kept apart from the ActionBase flags.
    // 0x58
    sead::BitFlag8 mFlags{};
    /// Counts the frames since the horse started soothing; see mDelayFrames_s.
    // 0x5c
    f32 mTimer{};
    /// Name of the actor to eat, or an empty string when nothing is being eaten.
    // 0x60
    sead::SafeString mName;
};
KSYS_CHECK_SIZE_NX150(HorseEatAction, 0x70);

}  // namespace uking::action
