#pragma once

#include "Game/Actor/Action/actionChemicalAttack.h"
#include "Game/Actor/actActorLinkEx.h"
#include "Game/Actor/actOffsetActorBind.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class ChemicalElectricWaterBall : public ChemicalAttack {
    SEAD_RTTI_OVERRIDE(ChemicalElectricWaterBall, ChemicalAttack)
public:
    explicit ChemicalElectricWaterBall(const InitArg& arg);
    ~ChemicalElectricWaterBall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    s32 getAttackPower() override;
    s32 getAttackPowerForPlayer() override;
    u32 getAttackAttr() override;

protected:
    void calc_() override;

    /// Returns whether any actor hit by this bullet is a player in a damage or death action.
    bool isPlayerInDamageOrDeathAction();

    // static_param at offset 0x90
    const int* mDeleteTime_s{};
    // static_param at offset 0x98
    const float* mTargetScale_s{};
    // static_param at offset 0xa0
    const bool* mScaleKeep_s{};
    // aitree_variable at offset 0xa8
    void* mChemicalBulletBindActor_a{};

    // 0xb0
    ksys::Timer mDeleteTimer{0.0f, 0.0f};
    // 0xbc
    bool mIsModelBound{};
    // 0xc0
    uking::act::OffsetActorBind mModelBindInfo;
    // 0x138
    ActorLinkEx mBulletLink;
    // 0x150
    bool mIsChemicalScaleApplied{};
    // 0x151
    bool mIsAddedToLimiter{};
};
KSYS_CHECK_SIZE_NX150(ChemicalElectricWaterBall, 0x158);

}  // namespace uking::action
