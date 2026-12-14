#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class TargetCircle : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TargetCircle, ksys::act::ai::Action)
public:
    explicit TargetCircle(const InitArg& arg);
    ~TargetCircle() override {}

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
    const float* mRotDist_s{};
    // dynamic_param at offset 0x38
    int* mRotDir_d{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mTargetPos_d{};

    ksys::VFRValue mMoveSpeedVFR;  // 0x48
    u8 _54[0x24];                  // 0x54
    f32 _78{};                     // 0x78
    s8 _7c{};                      // 0x7c
};
KSYS_CHECK_SIZE_NX150(TargetCircle, 0x80);

}  // namespace uking::action
