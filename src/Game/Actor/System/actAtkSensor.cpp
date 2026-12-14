#include "Game/Actor/System/actAtkSensor.h"

namespace uking::act {

AtkSensor::AtkSensor(ksys::act::Actor* actor) : ksys::act::PhysicsUserTag(actor) {}

AtkSensor::~AtkSensor() = default;

void AtkSensor::setAttackParams(f32 power_reduce, u32 attack_type, u32 attack_attr, u32 damage,
                                u32 attack_power, u32 impact, u32 shield_break_power, u32 dir_type,
                                bool flag, u32 value_3c, u32 value_40) {
    mAttackType = attack_type;
    mAttackAttr = attack_attr;
    mDamage = damage;
    mAttackPower = static_cast<s32>(attack_power);
    mPowerReduce = power_reduce;
    mImpact = impact;
    mShieldBreakPower = shield_break_power;
    mDirType = dir_type;
    mField3c = value_3c;
    mField40 = static_cast<s32>(value_40);
    mField48 = flag;
}

}  // namespace uking::act
