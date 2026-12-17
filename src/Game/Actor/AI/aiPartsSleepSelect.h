#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PartsSleepSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PartsSleepSelect, ksys::act::ai::Ai)
public:
    explicit PartsSleepSelect(const InitArg& arg);
    ~PartsSleepSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    bool isFailed() const override;
    bool isFinished() const override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the parts actor named by `mPartsName_s` is sleeping. A parts actor that is
    /// not present counts as sleeping.
    bool isPartsActorSleeping();

    // static_param at offset 0x38
    sead::SafeString mPartsName_s{};
};
KSYS_CHECK_SIZE_NX150(PartsSleepSelect, 0x48);

}  // namespace uking::ai
