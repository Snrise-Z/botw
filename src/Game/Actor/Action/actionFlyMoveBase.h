#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"

namespace uking::action {

class FlyMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FlyMoveBase, ksys::act::ai::Action)
public:
    explicit FlyMoveBase(const InitArg& arg);
    ~FlyMoveBase() override = default;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mSpeed_s{};
    // static_param at offset 0x28
    const float* mRotSpd_s{};
    // static_param at offset 0x30
    const float* mFinRotate_s{};
    // static_param at offset 0x38
    const float* mHorizontalFinRadius_s{};
    // static_param at offset 0x40
    const float* mTargetHeightOffset_s{};
    // static_param at offset 0x48
    const float* mRotRatio_s{};
    // static_param at offset 0x50
    const float* mVerticalFinLength_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // The remaining runtime state is not modelled yet.
    u8 _60[0x54];  // 0x60
    /* 0xb4 */ ksys::act::CCAccessor mCCAccessor;
    u8 _bc[0x4];  // 0xbc
};
KSYS_CHECK_SIZE_NX150(FlyMoveBase, 0xc0);

}  // namespace uking::action
