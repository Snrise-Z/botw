#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AwarenessScale : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AwarenessScale, ksys::act::ai::Ai)
public:
    explicit AwarenessScale(const InitArg& arg);
    ~AwarenessScale() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

protected:
    // static_param at offset 0x38
    const float* mScale_s{};

    // Scales of the awareness sensors saved by enter_() and restored by leave_().
    /* 0x40 */ f32 mSightScale;
    /* 0x44 */ f32 mHearingScale;
    /* 0x48 */ f32 mSenseScale;
    /* 0x4c */ f32 mWorryScale;
};
KSYS_CHECK_SIZE_NX150(AwarenessScale, 0x50);

}  // namespace uking::ai
