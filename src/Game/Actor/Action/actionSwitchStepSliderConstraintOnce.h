#pragma once

#include "Game/Actor/Action/actionSwitchStepSliderConstraint.h"

namespace uking::action {

class SwitchStepSliderConstraintOnce : public SwitchStepSliderConstraint {
    SEAD_RTTI_OVERRIDE(SwitchStepSliderConstraintOnce, SwitchStepSliderConstraint)
public:
    explicit SwitchStepSliderConstraintOnce(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void updateSwitchState(f32 dist) override;
    void applyButtonMotion(ksys::phys::RigidBody* body, const sead::Vector3f& impulse,
                           const sead::Vector3f& pos) override;
    void playInitialAS() override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(SwitchStepSliderConstraintOnce, 0xe8);

}  // namespace uking::action
