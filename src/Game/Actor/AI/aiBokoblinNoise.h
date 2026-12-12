#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class BokoblinNoise : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BokoblinNoise, ksys::act::ai::Ai)
public:
    explicit BokoblinNoise(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mMaxContinueNum_s{};
    // static_param at offset 0x40
    const int* mEnterNoiseRate_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};
    /* 0x50 */ s32 mContinueNum{-1};
};
KSYS_CHECK_SIZE_NX150(BokoblinNoise, 0x58);

}  // namespace uking::ai
