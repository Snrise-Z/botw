#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorsePrevRiddenStatusSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorsePrevRiddenStatusSelector, ksys::act::ai::Ai)
public:
    explicit HorsePrevRiddenStatusSelector(const InitArg& arg);
    ~HorsePrevRiddenStatusSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Selects the child that matches the ride state that was applied to the actor's rideable.
    void selectRiderTypeChild(ksys::act::ai::InlineParamPack* params);

protected:
};

}  // namespace uking::ai
