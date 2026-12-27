#pragma once

#include "Game/Actor/AI/aiCircleMoveInFluid.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CircleMoveInWater : public CircleMoveInFluid {
    SEAD_RTTI_OVERRIDE(CircleMoveInWater, CircleMoveInFluid)
public:
    explicit CircleMoveInWater(const InitArg& arg);
    ~CircleMoveInWater() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void initCenterPos() override;
    void getCenterPos(sead::Vector3f* out) const override;

    // static_param at offset 0xe0
    const float* mAllowMoveWaterDepth_s{};
    // dynamic_param at offset 0xe8
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(CircleMoveInWater, 0xf0);

}  // namespace uking::ai
