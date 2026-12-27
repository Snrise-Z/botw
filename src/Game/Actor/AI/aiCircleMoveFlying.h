#pragma once

#include "Game/Actor/AI/aiCircleMoveInFluid.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CircleMoveFlying : public CircleMoveInFluid {
    SEAD_RTTI_OVERRIDE(CircleMoveFlying, CircleMoveInFluid)
public:
    explicit CircleMoveFlying(const InitArg& arg);
    ~CircleMoveFlying() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void initCenterPos() override;
    void setCircleRadii(f32 radius_x, f32 radius_z, f32 rate) override;

    // static_param at offset 0xe0
    const bool* mIsCheckSafetyAreaRadius_s{};
    // static_param at offset 0xe8
    const bool* mIsUseHomePos_s{};
};
KSYS_CHECK_SIZE_NX150(CircleMoveFlying, 0xf0);

}  // namespace uking::ai
