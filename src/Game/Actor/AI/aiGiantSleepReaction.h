#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class GiantSleepReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GiantSleepReaction, ksys::act::ai::Ai)
public:
    explicit GiantSleepReaction(const InitArg& arg);
    ~GiantSleepReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // 0x38
    /// Set while the actor that triggered this reaction is outside its area.
    bool mIsOutsideArea{};
};
KSYS_CHECK_SIZE_NX150(GiantSleepReaction, 0x40);

}  // namespace uking::ai
