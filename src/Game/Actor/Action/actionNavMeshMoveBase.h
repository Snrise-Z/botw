#pragma once

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NavMeshMoveBase : public ActionEx {
    SEAD_RTTI_OVERRIDE(NavMeshMoveBase, ActionEx)
public:
    explicit NavMeshMoveBase(const InitArg& arg);
    ~NavMeshMoveBase() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void updateMoveSpeed();
    virtual void updateRotation();
    virtual void playMoveAS() = 0;

    // static_param at offset 0x20
    const int* mWeaponIdx_s{};
    // static_param at offset 0x28
    const float* mSpeed_s{};
    // static_param at offset 0x30
    const float* mRotSpd_s{};
    // static_param at offset 0x38
    const float* mFinRadius_s{};
    // static_param at offset 0x40
    const float* mFinRotate_s{};
    // static_param at offset 0x48
    const float* mAccRatio_s{};
    // static_param at offset 0x50
    const bool* mIsCheckCliff_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};

    // 0x60: movement state used by the functions that are not decompiled yet
    // (a time-scaled speed value, a rotation matrix and a few counters).
    u8 _60[0xa8 - 0x60];
};

}  // namespace uking::action
