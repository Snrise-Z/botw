#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class HopFlyByTriggers : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HopFlyByTriggers, ksys::act::ai::Action)
public:
    explicit HopFlyByTriggers(const InitArg& arg);
    ~HopFlyByTriggers() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Applies the hop velocity for a jump of @a height to the actor.
    void applyHopVelocity(f32 height);

    // static_param at offset 0x20
    const float* mXZSpeedMax_s{};
    // static_param at offset 0x28
    const float* mHopAccRatio_s{};
    // static_param at offset 0x30
    sead::SafeString mASName_s{};
    // 0x40
    ksys::act::CCAccessor mCCAccessor;
};
KSYS_CHECK_SIZE_NX150(HopFlyByTriggers, 0x48);

}  // namespace uking::action
