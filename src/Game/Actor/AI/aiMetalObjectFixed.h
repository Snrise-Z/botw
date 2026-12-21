#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MetalObjectFixed : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MetalObjectFixed, ksys::act::ai::Ai)
public:
    explicit MetalObjectFixed(const InitArg& arg);
    ~MetalObjectFixed() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    const bool* mIsFixedPlace_m{};
    /// Set by init_ and cleared by the first enter_; while it is set, enter_ applies the
    /// motion type the actor is configured with to its main rigid body.
    // 0x40
    bool mIsFirstEnter{};
};
KSYS_CHECK_SIZE_NX150(MetalObjectFixed, 0x48);

}  // namespace uking::ai
