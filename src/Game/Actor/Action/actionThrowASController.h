#pragma once

#include <math/seadVectorFwd.h>
#include "Game/Actor/Action/actionASController.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Drives the "throw" animation for Throw and lets the action query it for completion.
class ThrowASController : public ASController {
public:
    explicit ThrowASController(ksys::act::ai::ActionBase* owner) : ASController(owner) {}
    ~ThrowASController() override = default;

    void enter(ksys::act::ai::InlineParamPack* params) override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    // 0x18: static_param "ShootSpd"
    const float* mShootSpd_s{};
    // 0x20: static_param "ShootAng"
    const float* mShootAng_s{};
    // 0x28: static_param "BlurMax"
    const float* mBlurMax_s{};
    // 0x30: dynamic_param "TargetPos"
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(ThrowASController, 0x38);

}  // namespace uking::action
