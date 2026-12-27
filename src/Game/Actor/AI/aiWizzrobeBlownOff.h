#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class WizzrobeBlownOff : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WizzrobeBlownOff, ksys::act::ai::Ai)
public:
    explicit WizzrobeBlownOff(const InitArg& arg);
    ~WizzrobeBlownOff() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFinished() const override;
    bool isFailed() const override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mDrownDepth_s{};
    // static_param at offset 0x40
    const bool* mIsForceGetUp_s{};
    /* 0x48 */ bool mHasTriedChanceGetUp{};
    /* 0x49 */ bool mFrozenDuringChanceTime{};
};
KSYS_CHECK_SIZE_NX150(WizzrobeBlownOff, 0x50);

}  // namespace uking::ai
