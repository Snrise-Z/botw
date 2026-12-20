#pragma once

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Action/actionBlownOff.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class ElectricBlownOff : public BlownOff {
    SEAD_RTTI_OVERRIDE(ElectricBlownOff, BlownOff)
public:
    explicit ElectricBlownOff(const InitArg& arg);
    ~ElectricBlownOff() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Creates the electric "chemical bullet" parts actor that carries this action's effect.
    /// @return whether a parts actor is registered, either the newly created one or an existing
    ///         one found under this action's key.
    bool createChemicalBulletPartsActor(sead::Heap* heap);
    /// Copies the actor's transformation to the parts actor.
    void syncPartsActorToActorMtx();
    /// Puts the parts actor to sleep once the electric effect has ended.
    void sleepPartsActor();

    // static_param at offset 0x160
    const float* mVoltage_s{};
    // static_param at offset 0x168
    const int* mMaxTimer_s{};
    // static_param at offset 0x170
    const int* mMaxKeepTimer_s{};
    // static_param at offset 0x178
    sead::SafeString mElectricActorName_s{};
    // static_param at offset 0x188
    sead::SafeString mElectricActorKey_s{};
    // 0x198
    u32 _198 = 0;
    // 0x19c
    ksys::Timer mTimer{0.0f, 0.0f};
    // 0x1a8: -1 until the electric effect starts, 0 while it is running and 1 once the parts
    // actor has been put to sleep
    s8 mState = -1;
};
KSYS_CHECK_SIZE_NX150(ElectricBlownOff, 0x1b0);

}  // namespace uking::action
