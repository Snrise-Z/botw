#pragma once

#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class HorseRodeo : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HorseRodeo, ksys::act::ai::Action)
public:
    explicit HorseRodeo(const InitArg& arg);
    ~HorseRodeo() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Progress flags of the rodeo. Kept apart from the ActionBase flags.
    enum class Flag : u8 {
        /// Set on enter so that the finish check is skipped on the frame the rodeo AS was
        /// requested, while the animation is still starting up.
        ASRequested = 1,
        /// Set while the horse is being made to stop; cleared when the rodeo resumes.
        StopASRequested = 2,
    };

    /// Accumulates the calm-down progress of the horse; compared against
    /// Rideable::getCalmDownNum once the rodeo animation is playing.
    // 0x1c
    s32 mCalmDownCounter{};
    // 0x20
    sead::TypedBitFlag<Flag> mFlags{};
};
KSYS_CHECK_SIZE_NX150(HorseRodeo, 0x28);

}  // namespace uking::action
