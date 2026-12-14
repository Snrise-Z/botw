#include "Game/Actor/System/actAtkSensor.h"

namespace uking::act {

AtkSensor::AtkSensor(ksys::act::Actor* actor) : ksys::act::PhysicsUserTag(actor) {}

AtkSensor::~AtkSensor() = default;

void AtkSensor::setAttackParams(f32 power_reduce, u32 attack_type, u32 attack_attr, u32 damage,
                                u32 attack_power, u32 impact, u32 shield_break_power, u32 dir_type,
                                bool disable_direct_hit, u32 min_damage, u32 player_damage) {
    mAttackType = attack_type;
    mAttackAttr = attack_attr;
    mDamage = damage;
    mAttackPower = static_cast<s32>(attack_power);
    mPowerReduce = power_reduce;
    mImpact = impact;
    mShieldBreakPower = shield_break_power;
    mDirType = dir_type;
    mMinDamage = min_damage;
    mPlayerDamage = static_cast<s32>(player_damage);
    mDisableDirectHit = disable_direct_hit;
}

}  // namespace uking::act
