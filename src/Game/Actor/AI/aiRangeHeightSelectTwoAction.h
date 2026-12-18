#pragma once

#include "Game/Actor/AI/aiRangeSelectTwoAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RangeHeightSelectTwoAction : public RangeSelectTwoAction {
    SEAD_RTTI_OVERRIDE(RangeHeightSelectTwoAction, RangeSelectTwoAction)
public:
    explicit RangeHeightSelectTwoAction(const InitArg& arg);
    ~RangeHeightSelectTwoAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFarFromTarget() const override;

protected:
    // static_param at offset 0x70
    const float* mMaxY_s{};
    // static_param at offset 0x78
    const float* mMinY_s{};
};
KSYS_CHECK_SIZE_NX150(RangeHeightSelectTwoAction, 0x80);

}  // namespace uking::ai
