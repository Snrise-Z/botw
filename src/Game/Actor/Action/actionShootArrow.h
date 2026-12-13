#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class ShootArrow : public ActionEx {
    SEAD_RTTI_OVERRIDE(ShootArrow, ActionEx)
public:
    explicit ShootArrow(const InitArg& arg);
    ~ShootArrow() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mStopSpeedRatio_s{};
    // static_param at offset 0x28
    const float* mStopRotSpeedRatio_s{};
    // static_param at offset 0x30
    const int* mWeaponIdx_s{};
    // static_param at offset 0x38
    const float* mOffsetRangeMin_s{};
    // static_param at offset 0x40
    const float* mOffsetRangeMax_s{};
    // static_param at offset 0x48
    const float* mOffsetRateByDist_s{};
    // static_param at offset 0x50
    const float* mOffsetRangeMinOutOfScreen_s{};
    // static_param at offset 0x58
    const float* mOffsetRangeMaxOutOfScreen_s{};
    // static_param at offset 0x60
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // 0x78
    ksys::VFRValue mSpeedVFR{0.0f};
    // 0x84
    ksys::VFRVec3f mGravityVFR;
    // 0xa8
    f32 mSpeed = 0;
    // 0xac
    u8 mIsMoving = 0;
};
KSYS_CHECK_SIZE_NX150(ShootArrow, 0xb0);

}  // namespace uking::action
