#include "Game/Actor/Action/actionStopChargeChemicalWeaponPower.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actWeapon.h"
#include "Game/Actor/actWeaponChemicalEnergy.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

StopChargeChemicalWeaponPower::StopChargeChemicalWeaponPower(const InitArg& arg)
    : SetChemicalWeaponPower(arg) {}

StopChargeChemicalWeaponPower::~StopChargeChemicalWeaponPower() = default;

bool StopChargeChemicalWeaponPower::init_(sead::Heap* heap) {
    return SetChemicalWeaponPower::init_(heap);
}

void StopChargeChemicalWeaponPower::loadParams_() {
    SetChemicalWeaponPower::loadParams_();
}

bool StopChargeChemicalWeaponPower::oneShot_() {
    auto* actor = mActor;
    if (!sead::IsDerivedFrom<ksys::act::WeaponBase>(actor))
        return true;

    auto* as_list = actor->getASList();
    if (!as_list)
        return false;

    auto* weapon = static_cast<uking::act::Weapon*>(actor);
    if (weapon->mChemicalEnergy)
        uking::act::drainChemicalEnergy(weapon->mChemicalEnergy);
    if (weapon->mChemicalEnergy)
        weapon->mChemicalEnergy->mFlags |= 0x10;

    updateChargeASForPower(0.0f);
    setChemicalPowerEffect(0.0f, false);
    as_list->invokeSequenceFunction(0, 1, &ksys::as::Sequence::setModelEffectAmount, 0.0f);
    return true;
}

}  // namespace uking::action
