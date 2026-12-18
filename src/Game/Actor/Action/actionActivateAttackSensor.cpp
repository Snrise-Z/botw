#include "Game/Actor/Action/actionActivateAttackSensor.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ActivateAttackSensor::ActivateAttackSensor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ActivateAttackSensor::~ActivateAttackSensor() = default;

bool ActivateAttackSensor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the same attack parameters are loaded and passed in the same order; the compiler
// only assigns different registers while gathering the parameter pointers.
void ActivateAttackSensor::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(*mFramesActive_s);
    mIsSensorRemoved = false;

    if (*mIsChangeable_s)
        mFlags.set(Flag::Changeable);

    auto* sensor = uking::act::getActorAttackSensor(mActor);
    const s32 attack_type = *mAtType_s;
    const s32 attack_attr = *mAtAttr_s;
    const s32 damage = *(*mUseMapUnitParamForDamage_s ? mAttackPower_m : mAtDamage_s);
    const s32 attack_power = *mAtPower_s;
    const f32 power_reduce = static_cast<f32>(*mAtPowerReduce_s);
    const s32 impact = *mAtImpact_s;
    const s32 shield_break_power = *mAtShieldBreakPower_s;
    const s32 dir_type = *mAtDirType_s;
    sensor->setAttackParams(power_reduce, attack_type, attack_attr, damage, attack_power, impact,
                            shield_break_power, dir_type, false, 1, 0xffffffff);

    uking::act::addAtkBodyToWorldByName(mActor, mAtkSensorName_s, nullptr);
    uking::act::enableAtkSensorBodyByName(mActor, mAtkSensorName_s, nullptr);
}

void ActivateAttackSensor::leave_() {
    uking::act::removeAtkBodyFromWorldByName(mActor, mAtkSensorName_s);
    uking::act::setAtkBodyNoHitByName(mActor, mAtkSensorName_s, nullptr);
}

void ActivateAttackSensor::loadParams_() {
    getStaticParam(&mAtDamage_s, "AtDamage");
    getStaticParam(&mAtPower_s, "AtPower");
    getStaticParam(&mAtPowerReduce_s, "AtPowerReduce");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mAtShieldBreakPower_s, "AtShieldBreakPower");
    getStaticParam(&mAtType_s, "AtType");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mAtDirType_s, "AtDirType");
    getStaticParam(&mFramesActive_s, "FramesActive");
    getStaticParam(&mIsSuccessFinishCounterEnd_s, "IsSuccessFinishCounterEnd");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mUseMapUnitParamForDamage_s, "UseMapUnitParamForDamage");
    getStaticParam(&mAtkSensorName_s, "AtkSensorName");
    getMapUnitParam(&mAttackPower_m, "AttackPower");
}

void ActivateAttackSensor::calc_() {
    if (mIsSensorRemoved)
        return;

    mTimer.update();
    if (!(mTimer.value <= sead::Mathf::epsilon()))
        return;

    uking::act::removeAtkBodyFromWorldByName(mActor, mAtkSensorName_s);
    uking::act::setAtkBodyNoHitByName(mActor, mAtkSensorName_s, nullptr);
    mIsSensorRemoved = true;

    if (*mIsSuccessFinishCounterEnd_s)
        setFinished();
}

}  // namespace uking::action
