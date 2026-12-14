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

    /// Sets the attack parameters (the actor parameters "AtType", "AtAttr", "AtDamage",
    /// "AtPower", "AtPowerReduce", "AtImpact", "AtShieldBreakPower", "AtDirType", ...).
    void setAttackParams(f32 power_reduce, u32 attack_type, u32 attack_attr, u32 damage,
                         u32 attack_power, u32 impact, u32 shield_break_power, u32 dir_type,
                         bool flag, u32 value_3c, u32 value_40);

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
    /* 0x3c */ u32 mField3c = 1;
    /* 0x40 */ s32 mField40 = -1;
    /* 0x44 */ u32 mField44 = 0;
    /* 0x48 */ u8 mField48 = 0;
    /* 0x49 */ u8 _49 = 0;
    /* 0x4a */ u8 mField4a = 0;
};

/// @return the attack sensor of @a actor, or nullptr if it does not have one.
AtkSensor* getActorAttackSensor(ksys::act::Actor* actor);

}  // namespace uking::act
