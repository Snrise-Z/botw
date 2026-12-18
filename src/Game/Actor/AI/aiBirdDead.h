#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class BirdDead : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(BirdDead, ksys::act::ai::Ai)
public:
    explicit BirdDead(const InitArg& arg);
    ~BirdDead() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mGravityScale_s{};
    /// Gravity factor the character controller had before this AI changed it; restored on leave.
    /* 0x40 */ float mSavedGravityFactor{1.0f};
};
KSYS_CHECK_SIZE_NX150(BirdDead, 0x48);

}  // namespace uking::ai
