#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class StunWithDamageReaction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(StunWithDamageReaction, ksys::act::ai::Ai)
public:
    explicit StunWithDamageReaction(const InitArg& arg);
    ~StunWithDamageReaction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    const int* mTimer_s{};
    const float* mForceEndLifeRatio_s{};
    f32 mStunTimer{};
    bool mFirstFrame{};
};
KSYS_CHECK_SIZE_NX150(StunWithDamageReaction, 0x50);

}  // namespace uking::ai
