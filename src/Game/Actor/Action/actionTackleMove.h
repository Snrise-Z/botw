#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class TackleMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TackleMove, ksys::act::ai::Action)
public:
    explicit TackleMove(const InitArg& arg);
    ~TackleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Writes the current target position to @a out.
    virtual void getTargetPos(sead::Vector3f* out);
    /// Called when the target has been reached.
    virtual void onReachTarget();
    virtual f32 getTargetSpeed();
    virtual f32 getSpeedChaseRatio();

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mRotSpd_s{};
    // static_param at offset 0x38
    const float* mFailAngle_s{};
    // static_param at offset 0x40
    const float* mBaseRotRatio_s{};
    // static_param at offset 0x48
    const float* mFinRadius_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};

    // 0x58: state used by calc_() that is not decompiled yet.
    u8 _58[0xc]{};
    // 0x64: state used by calc_() that is not decompiled yet.
    u8 _64[0x24];
};

}  // namespace uking::action
