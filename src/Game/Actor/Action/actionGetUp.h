#pragma once

#include "Game/Actor/Action/actionGetUpBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class GetUp : public GetUpBase {
    SEAD_RTTI_OVERRIDE(GetUp, GetUpBase)
public:
    explicit GetUp(const InitArg& arg);
    ~GetUp() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x148
    const float* mRotRatio_s{};

    // 0x150
    ksys::VFRValue mRotRatioVFR{};
};

}  // namespace uking::action
