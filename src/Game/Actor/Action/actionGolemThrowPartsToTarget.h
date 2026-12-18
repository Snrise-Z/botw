#pragma once

#include "Game/Actor/Action/actionGolemThrowPartsBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GolemThrowPartsToTarget : public GolemThrowPartsBase {
    SEAD_RTTI_OVERRIDE(GolemThrowPartsToTarget, GolemThrowPartsBase)
public:
    explicit GolemThrowPartsToTarget(const InitArg& arg);
    ~GolemThrowPartsToTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    void calcPartLaunchVelocityAndMtx(sead::Vector3f* velocity, sead::Vector3f* ang_vel,
                                      sead::Matrix34f* mtx, ksys::phys::RigidBody* rb) override;

protected:
    void calc_() override;

    // static_param at offset 0x118
    const float* mShootPitchMin_s{};
    // static_param at offset 0x120
    const float* mShootPitchMax_s{};
    // dynamic_param at offset 0x128
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(GolemThrowPartsToTarget, 0x130);

}  // namespace uking::action
