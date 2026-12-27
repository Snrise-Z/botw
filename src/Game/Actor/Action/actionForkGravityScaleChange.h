#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkGravityScaleChange : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForkGravityScaleChange, ksys::act::ai::Action)
public:
    explicit ForkGravityScaleChange(const InitArg& arg);
    ~ForkGravityScaleChange() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /* 0x20 */ const float* mScale_s{};
    /* 0x28 */ f32 mSavedGravityFactor = 1.0f;
};
KSYS_CHECK_SIZE_NX150(ForkGravityScaleChange, 0x30);

}  // namespace uking::action
