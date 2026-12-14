#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRiddenStatusSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseRiddenStatusSelector, ksys::act::ai::Ai)
public:
    explicit HorseRiddenStatusSelector(const InitArg& arg);
    ~HorseRiddenStatusSelector() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Selects the child that matches the actor that is currently riding the horse.
    void changeToRiderChild(ksys::act::ai::InlineParamPack* params);
};

}  // namespace uking::ai
