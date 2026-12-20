#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionStopASIgnite.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class TurnIgnite : public StopASIgnite {
    SEAD_RTTI_OVERRIDE(TurnIgnite, StopASIgnite)
public:
    explicit TurnIgnite(const InitArg& arg);
    ~TurnIgnite() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x80
    const float* mRotSpd_s{};
    // dynamic_param at offset 0x88
    sead::Vector3f* mTargetPos_d{};
    // 0x90: rotation speed in radians per frame, smoothed towards RotSpd and used as the maximum
    // angle the actor may turn by.
    ksys::VFRValue mRotSpdVFR;
    // 0x9c: rotation towards the target, applied to the character controller
    sead::Matrix33f mRotationMtx;
    // 0xc0: movement speed, damped every frame and applied to the character controller
    ksys::VFRValue mSpeedVFR;
};
KSYS_CHECK_SIZE_NX150(TurnIgnite, 0xd0);

}  // namespace uking::action
