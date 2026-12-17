#pragma once

#include "Game/Actor/Damage/actDamageMgrWeapon.h"

namespace uking::act {

/// The damage manager used by shield actors.
class DamageMgrShield : public DamageMgrWeapon {
    SEAD_RTTI_OVERRIDE(DamageMgrShield, DamageMgrWeapon)
public:
    explicit DamageMgrShield(ksys::act::Actor* actor);
    ~DamageMgrShield() override;

    void calcDamage() override;
    s32 getNumCallbacks() override;
    void resetDamage() override;

    void setLifeDamage(f32 damage) override;
    s32 getLifeDamage() override;
    bool isShieldDamageApplied() override;

private:
    /// Damage dealt while the shield is being ridden on the ground.
    /// Returns whether shield surf damage was dealt.
    bool shieldSurfDamageLogic(s32* damage, s32* impulse, s32* minDmg, s32* reactionType,
                               s32* damageType, s32* damageCauseFlags);

    /// Damage dealt to the shield itself when an attack is blocked.
    /// Returns whether shield damage was dealt.
    bool shieldDamageLogic(s32* damage, s32* impulse, s32* minDmg, s32* reactionType,
                           s32* damageType, s32* damageCauseFlags);

    /// Time the shield has been ridden on the ground while moving.
    /* 0x68 */ f32 mSurfTimer;
    /// Time the shield has been airborne while the player is shield surfing.
    /* 0x6c */ f32 mSurfAirTimer;
    /// Durability damage dealt by the shield per surf hit.
    /* 0x70 */ s32 mLifeDamage;
    /// Whether the shield was damaged by an attack this frame.
    /* 0x74 */ bool mShieldDamageApplied;
};
KSYS_CHECK_SIZE_NX150(DamageMgrShield, 0x78);

}  // namespace uking::act
