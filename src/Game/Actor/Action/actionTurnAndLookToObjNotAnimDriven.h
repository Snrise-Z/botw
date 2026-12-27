#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionTurnAndLookToObjBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys::phys {
class CharacterController;
}

namespace uking::action {

class TurnAndLookToObjNotAnimDriven : public TurnAndLookToObjBase {
    SEAD_RTTI_OVERRIDE(TurnAndLookToObjNotAnimDriven, TurnAndLookToObjBase)
public:
    explicit TurnAndLookToObjNotAnimDriven(const InitArg& arg);
    ~TurnAndLookToObjNotAnimDriven() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void startTurn();
    virtual void updateTurn(ksys::phys::CharacterController* cc);

    // dynamic_param at offset 0xc8
    float* mRotSpdMax_d{};
    // dynamic_param at offset 0xd0
    float* mRotSpdMin_d{};
    // dynamic_param at offset 0xd8
    float* mRotInitSpd_d{};
    // dynamic_param at offset 0xe0
    float* mRotAccel_d{};
    // dynamic_param at offset 0xe8
    float* mRotRate_d{};

    /// Set once the turn has run to completion.
    /* 0xf0 */ bool mTurnFinished = false;
    /// Set when the turn should no longer be applied to the character controller.
    /* 0xf1 */ bool mTurnInterrupted = false;
    /// The current rotation speed, interpolated towards the configured speed.
    /* 0xf4 */ ksys::VFRValue mRotSpeedVFR;
    /* 0x100 */ sead::Matrix33f mRotationMtx;
};

KSYS_CHECK_SIZE_NX150(TurnAndLookToObjNotAnimDriven, 0x128);

}  // namespace uking::action
