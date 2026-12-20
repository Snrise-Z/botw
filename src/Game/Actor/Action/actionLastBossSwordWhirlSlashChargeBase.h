#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class LastBossSwordWhirlSlashChargeBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(LastBossSwordWhirlSlashChargeBase, ksys::act::ai::Action)
public:
    explicit LastBossSwordWhirlSlashChargeBase(const InitArg& arg);
    ~LastBossSwordWhirlSlashChargeBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// This virtual is part of the original vtable, but it is empty in this class and in every
    /// derived class and is never called, so the original name and purpose of the hook are
    /// unknown.
    virtual void noop() {}

    // static_param at offset 0x20
    const float* mChargeTime_s{};
    // static_param at offset 0x28
    const float* mInitSpeed_s{};
    // dynamic_param at offset 0x30
    sead::Vector3f* mTargetPos_d{};
    // 0x38: time left until the charge ends
    ksys::Timer mTimer;
    // 0x44: charge speed, decaying over time towards a fraction of the distance to the target
    ksys::VFRValue mSpeedVFR;
    // 0x50: rotation towards the target, applied to the character controller
    sead::Matrix33f mRotationMtx;
};
KSYS_CHECK_SIZE_NX150(LastBossSwordWhirlSlashChargeBase, 0x78);

}  // namespace uking::action
