#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WetSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WetSelect, ksys::act::ai::Ai)
public:
    explicit WetSelect(const InitArg& arg);
    ~WetSelect() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    const float* mWetRateThreashold_s{};
};
KSYS_CHECK_SIZE_NX150(WetSelect, 0x40);

}  // namespace uking::ai
