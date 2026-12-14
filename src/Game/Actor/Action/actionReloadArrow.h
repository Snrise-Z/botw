#pragma once

#include <math/seadVector.h>

#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class ReloadArrow : public ActionEx {
    SEAD_RTTI_OVERRIDE(ReloadArrow, ActionEx)
public:
    explicit ReloadArrow(const InitArg& arg);
    ~ReloadArrow() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    void calc_() override;

    void updateTurnAngularVelocity();

    // static_param at offset 0x20
    const float* mRotSpeed_s{};
    // static_param at offset 0x28
    const float* mStopSpeedRatio_s{};
    // static_param at offset 0x30
    const int* mWeaponIdx_s{};
    // dynamic_param at offset 0x38
    sead::Vector3f* mTargetPos_d{};
    // 0x40: the actor's speed
    ksys::VFRValue mSpeedVFR{0.0f};
    // 0x4c: the angular velocity the character controller should be given
    ksys::VFRVec3f mAngularVelocityVFR;
    // 0x70: the angular speed around the turn axis
    f32 mTurnAngularVelocity{};
};
KSYS_CHECK_SIZE_NX150(ReloadArrow, 0x78);

}  // namespace uking::action
