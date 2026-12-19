#include "Game/Actor/Action/actionChargeChemicalWeaponPower.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ChargeChemicalWeaponPower::ChargeChemicalWeaponPower(const InitArg& arg)
    : SetChemicalWeaponPower(arg) {}

ChargeChemicalWeaponPower::~ChargeChemicalWeaponPower() = default;

bool ChargeChemicalWeaponPower::init_(sead::Heap* heap) {
    return SetChemicalWeaponPower::init_(heap);
}

void ChargeChemicalWeaponPower::enter_(ksys::act::ai::InlineParamPack* params) {
    SetChemicalWeaponPower::enter_(params);

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(mActor);
    if (!weapon)
        return;

    if (auto* chemical_energy = weapon->mChemicalEnergy)
        chemical_energy->mFlags &= ~0x10;
}

void ChargeChemicalWeaponPower::leave_() {
    SetChemicalWeaponPower::leave_();
}

void ChargeChemicalWeaponPower::loadParams_() {
    SetChemicalWeaponPower::loadParams_();
}

void ChargeChemicalWeaponPower::calc_() {
    SetChemicalWeaponPower::calc_();

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(mActor);
    if (!weapon)
        return;

    auto* as_list = weapon->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    as_list->invokeSequenceFunction(0, 1, &ksys::as::Sequence::setModelEffectAmount, 1.0f);

    if (!weapon->mChemicalEnergy) {
        setFailed();
        return;
    }

    const s32 max_energy =
        static_cast<s32>(uking::act::getChemicalEnergyMax(weapon->mChemicalEnergy));
    if (max_energy < 1) {
        setFailed();
        return;
    }

    f32 energy = 0.0f;
    if (weapon->mChemicalEnergy)
        energy = weapon->mChemicalEnergy->mEnergy;

    const f32 ratio = energy / static_cast<f32>(max_energy);
    const bool power_on = weapon->hasChemicalEnergyForUse();

    updateChargeASForPower(ratio);
    setChemicalPowerEffect(ratio, power_on);

    bool loop_event_on = false;
    if (weapon->mChemicalEnergy)
        loop_event_on = (weapon->mChemicalEnergy->mFlags >> 3) & 1;

    emitChargeLoopEvent(loop_event_on);
}

}  // namespace uking::action
