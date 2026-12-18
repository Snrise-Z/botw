#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class ForkNoHitGroundCrawl : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkNoHitGroundCrawl, ksys::act::ai::Action)
public:
    explicit ForkNoHitGroundCrawl(const InitArg& arg);
    ~ForkNoHitGroundCrawl() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mMaxSpeed_s{};
    // static_param at offset 0x28
    const float* mEndRadius_s{};
    // dynamic_param at offset 0x30
    sead::Vector3f* mTargetPos_d{};
    // 0x38
    ksys::VFRValue mSpeed{};
};

KSYS_CHECK_SIZE_NX150(ForkNoHitGroundCrawl, 0x48);

}  // namespace uking::action
