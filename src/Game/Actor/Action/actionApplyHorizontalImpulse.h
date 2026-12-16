#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ApplyHorizontalImpulse : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ApplyHorizontalImpulse, ksys::act::ai::Action)
public:
    explicit ApplyHorizontalImpulse(const InitArg& arg);
    ~ApplyHorizontalImpulse() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    sead::Vector3f* mDynVel_d{};
    // dynamic_param at offset 0x28
    sead::Vector3f* mDynAngVel_d{};
    // map_unit_param at offset 0x30
    const bool* mIsBreakable_m{};
    // map_unit_param at offset 0x38
    const bool* mEnableToEmitSpEffect_m{};
    // 0x40: zero-initialised together with mIsUnstable but never read by any decompiled
    // function; needed to keep the class size at its original value.
    sead::Vector3f _40 = sead::Vector3f::zero;
    /// Whether the actor has been unstable since the impulse was applied. Once the actor
    /// becomes stable again, the rigid body is fixed.
    // 0x4c
    bool mIsUnstable = false;
};
KSYS_CHECK_SIZE_NX150(ApplyHorizontalImpulse, 0x50);

}  // namespace uking::action
