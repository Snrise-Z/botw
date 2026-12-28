#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionArrowChargeAndShoot.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class TurnAndChargeAndShoot : public ArrowChargeAndShoot {
    SEAD_RTTI_OVERRIDE(TurnAndChargeAndShoot, ArrowChargeAndShoot)
public:
    explicit TurnAndChargeAndShoot(const InitArg& arg);
    ~TurnAndChargeAndShoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void applyMoveReduce() override;

protected:
    void calc_() override;

    s32 getTurnDirectionSign() const;
    void turnTowardTarget();

    // static_param at offset 0xb0
    const float* mRotSpeed_s{};
    /* 0xb8 */ sead::Matrix33f mRotationMtx;
    /* 0xdc */ ksys::VFRValue mTurnSpeed;
    /* 0xe8 */ s32 mTurnDirectionSign{};
};
KSYS_CHECK_SIZE_NX150(TurnAndChargeAndShoot, 0xf0);

}  // namespace uking::action
