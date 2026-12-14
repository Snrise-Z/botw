#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// The user tag attached to an attack sensor rigid body. It carries the attack parameters that
/// are copied into the resulting attack information (SensorAttackInfo).
class AtkSensor : public ksys::act::PhysicsUserTag {
    SEAD_RTTI_OVERRIDE(AtkSensor, ksys::act::PhysicsUserTag)
public:
    explicit AtkSensor(ksys::act::Actor* actor);
    ~AtkSensor() override;

    /// Sets the attack parameters. Most of them correspond to the actor parameters "AtType",
    /// "AtAttr", "AtDamage", "AtPower", "AtPowerReduce", "AtImpact", "AtShieldBreakPower"
    /// and "AtDirType"; @a min_damage and @a player_damage are the minimum damage that is always
    /// dealt and the damage used against the player, respectively.
    void setAttackParams(f32 power_reduce, u32 attack_type, u32 attack_attr, u32 damage,
                         u32 attack_power, u32 impact, u32 shield_break_power, u32 dir_type,
                         bool disable_direct_hit, u32 min_damage, u32 player_damage);

    /* 0x18 */ u32 mAttackType = 0;
    /* 0x1c */ u32 mAttackAttr = 0;
    /// Attribute mask used to check whether the attack can affect a target.
    /* 0x20 */ u32 mAttackAttrMask = 0xffffffff;
    /* 0x24 */ u32 mDamage = 0;
    /* 0x28 */ s32 mAttackPower = 0;
    /* 0x2c */ f32 mPowerReduce = 0;
    /* 0x30 */ u32 mImpact = 0;
    /* 0x34 */ u32 mShieldBreakPower = 1;
    /* 0x38 */ u32 mDirType = 0xffffffff;
    /// Lower bound applied to the damage that is copied into the resulting SensorAttackInfo.
    /* 0x3c */ u32 mMinDamage = 1;
    /// Damage used instead of mDamage when the target is the player.
    /* 0x40 */ s32 mPlayerDamage = -1;
    /// Incremented whenever an attack sensor body is added to the world or enabled; it is used to
    /// invalidate the recorded hit history.
    /* 0x44 */ u32 mAtkBodyAddCount = 0;
    /// When set, contact points collected by the sensor are not registered as direct hits.
    /* 0x48 */ u8 mDisableDirectHit = 0;
    /// Set once an attack sensor body has been added to the world or enabled.
    /* 0x49 */ u8 mIsEnabled = 0;
    /// When set, hits from this sensor are treated as guarded even if the target is not guarding.
    /* 0x4a */ u8 mForceGuard = 0;
};
KSYS_CHECK_SIZE_NX150(AtkSensor, 0x50);

/// @return the attack sensor of @a actor, or nullptr if it does not have one.
AtkSensor* getActorAttackSensor(ksys::act::Actor* actor);

}  // namespace uking::act
