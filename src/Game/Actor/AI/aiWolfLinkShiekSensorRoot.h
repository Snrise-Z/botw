#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WolfLinkShiekSensorRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WolfLinkShiekSensorRoot, ksys::act::ai::Ai)
public:
    explicit WolfLinkShiekSensorRoot(const InitArg& arg);
    ~WolfLinkShiekSensorRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mDistanceUntilUpdateTarget_s{};
    // dynamic_param at offset 0x40
    bool* mUpdateTarget_d{};
    /// Square of the distance until the target is updated; -1 when the static param is unset.
    // 0x48
    f32 mDistanceUntilUpdateTargetSq = -1.0f;
};
KSYS_CHECK_SIZE_NX150(WolfLinkShiekSensorRoot, 0x50);

}  // namespace uking::ai
