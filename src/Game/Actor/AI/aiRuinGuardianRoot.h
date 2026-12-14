#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RuinGuardianRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RuinGuardianRoot, ksys::act::ai::Ai)
public:
    explicit RuinGuardianRoot(const InitArg& arg);
    ~RuinGuardianRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mSweepFrame_s{};
    // static_param at offset 0x40
    const float* mDropThreshold_s{};
    // 0x48
    s8 mCounter{};
};

KSYS_CHECK_SIZE_NX150(RuinGuardianRoot, 0x50);

}  // namespace uking::ai
