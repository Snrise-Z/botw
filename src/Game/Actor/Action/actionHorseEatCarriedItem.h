#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseEatCarriedItem : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HorseEatCarriedItem, ksys::act::ai::Action)
public:
    explicit HorseEatCarriedItem(const InitArg& arg);
    ~HorseEatCarriedItem() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Progress flags of the eat sequence. Kept apart from the ActionBase flags.
    enum class Flag : u8 {
        /// Set on enter so that the AS-finish check is skipped on the entry frame, while the
        /// animation the action requested is still starting up.
        ASRequested = 1,
        /// Set once the eat animation has been started with getASEventForFirstSlot.
        ASStarted = 2,
    };

    // static_param at offset 0x20
    const float* mThresholdForEat_s{};
    // static_param at offset 0x28
    const sead::Vector3f* mCarriedItemPosRTYOffset_s{};
    // static_param at offset 0x30
    const sead::Vector3f* mCarriedItemPosRTYWidth_s{};
    // static_param at offset 0x38
    const float* mDelayFrames_s{};
    // dynamic_param at offset 0x40
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x48
    sead::TypedBitFlag<Flag> mFlags{};
    /// Counts the frames since the horse started soothing; see mDelayFrames_s.
    // 0x4c
    f32 mTimer{};
    /// Name of the actor to eat, or an empty string when nothing is being eaten.
    // 0x50
    sead::SafeString mName;
};
KSYS_CHECK_SIZE_NX150(HorseEatCarriedItem, 0x60);

}  // namespace uking::action
