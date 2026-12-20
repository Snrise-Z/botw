#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class LandHumEnemyThrowWeapon : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LandHumEnemyThrowWeapon, ksys::act::ai::Ai)
public:
    explicit LandHumEnemyThrowWeapon(const InitArg& arg);
    ~LandHumEnemyThrowWeapon() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    void calc_() override;

    /// Changes to the child that makes the enemy throw its weapon.
    void changeToWeaponThrowChild();
    /// Resets the enemy's weapon slot and changes to the "anger" child.
    void changeToAngerChild();
    /// Changes to the child that makes the enemy pick up a nearby weapon.
    /// @return whether the child was changed.
    bool changeToAcquireWeaponChild();

    /// @return whether the weapon in the enemy's weapon slot is currently thrown.
    bool isWeaponThrown() const;
    /// @return whether the thrown weapon is held by the player (or the slot is empty).
    bool isThrownWeaponHeldByPlayerMaybe() const;
    /// @return whether the thrown weapon has settled and the throw can be considered over.
    bool hasThrownWeaponSettledMaybe() const;

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mThrowWeaponNearDist_s{};
    // static_param at offset 0x48
    const int* mWaitTimeMax_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // 0x58
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    // 0x64
    bool mIsWeaponThrown{};
};
KSYS_CHECK_SIZE_NX150(LandHumEnemyThrowWeapon, 0x68);

}  // namespace uking::ai
