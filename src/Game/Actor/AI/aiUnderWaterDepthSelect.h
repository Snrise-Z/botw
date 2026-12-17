#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class UnderWaterDepthSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(UnderWaterDepthSelect, ksys::act::ai::Ai)
public:
    explicit UnderWaterDepthSelect(const InitArg& arg);
    ~UnderWaterDepthSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    void calc_() override;
    // static_param at offset 0x38
    const float* mDeepDepth_s{};
    // static_param at offset 0x40
    const bool* mOnEnterOnly_s{};
    // static_param at offset 0x48
    const bool* mForceDeepChange_s{};
};
KSYS_CHECK_SIZE_NX150(UnderWaterDepthSelect, 0x50);

}  // namespace uking::ai
