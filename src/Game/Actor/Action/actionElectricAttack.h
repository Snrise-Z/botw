#pragma once

#include "Game/Actor/Action/actionTimeredASPlay.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class ElectricAttack : public TimeredASPlay {
    SEAD_RTTI_OVERRIDE(ElectricAttack, TimeredASPlay)
public:
    explicit ElectricAttack(const InitArg& arg);
    ~ElectricAttack() override;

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
    /// Copies the actor's transformation to the parts actor and sets its scale-up time.
    void setupBulletPartsActor();
    /// Returns whether the parts actor's bullet is active, that is, whether it has hit a player
    /// that is in a damage or death action.
    bool isPartsActorBulletActive();
    /// Puts the parts actor to sleep once the electric effect has ended.
    void sleepPartsActor();

    // static_param at offset 0x60
    const float* mVoltage_s{};
    // static_param at offset 0x68
    const int* mMaxTimer_s{};
    // static_param at offset 0x70
    const int* mMaxKeepTimer_s{};
    // static_param at offset 0x78
    const int* mHitAfterTime_s{};
    // static_param at offset 0x80
    sead::SafeString mElectricActorName_s{};
    // static_param at offset 0x90
    sead::SafeString mElectricActorKey_s{};
    // 0xa0
    u32 _a0{};
    // 0xa4: counts down from the max keep time
    ksys::Timer mKeepTimer{0.0f, 0.0f};
    // 0xb0: counts down from the hit-after time, once the bullet has become active
    ksys::Timer mHitAfterTimer{0.0f, 0.0f};
    // 0xbc: set once the parts actor's bullet has become active
    bool mBulletActivated{};
};
KSYS_CHECK_SIZE_NX150(ElectricAttack, 0xc0);

}  // namespace uking::action
