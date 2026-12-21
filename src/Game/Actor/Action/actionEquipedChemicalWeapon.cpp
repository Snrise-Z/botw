#include "Game/Actor/Action/actionEquipedChemicalWeapon.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actWeapon.h"
#include "Game/Actor/actWeaponChemicalEnergy.h"

namespace uking::action {

EquipedChemicalWeapon::EquipedChemicalWeapon(const InitArg& arg) : EquipedAction(arg) {}

EquipedChemicalWeapon::~EquipedChemicalWeapon() = default;

void EquipedChemicalWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    EquipedAction::enter_(params);
}

bool EquipedChemicalWeapon::shouldDrainChemicalEnergy() {
    auto* weapon = sead::DynamicCast<uking::act::Weapon>(mActor);
    if (!weapon)
        return false;

    // A depleted weapon has nothing left to drain.
    if (weapon->mChemicalEnergy && (weapon->mChemicalEnergy->mFlags & 1))
        return false;

    weapon = sead::DynamicCast<uking::act::Weapon>(mActor);
    if (!weapon)
        return false;

    return weapon->isParentPlayer() && !weapon->hasChemicalEnergyForUse() &&
           weapon->mPendingDataSet &&
           (weapon->mPendingData.action == 0 || weapon->mPendingData.action == 2);
}

void EquipedChemicalWeapon::calc_() {
    EquipedAction::calc_();

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(mActor);
    if (weapon && weapon->isParentPlayer() && weapon->hasChemicalEnergyForUse() &&
        weapon->mPendingDataSet &&
        (weapon->mPendingData.action == 0 || weapon->mPendingData.action == 2)) {
        // Using the chemical action consumes energy and keeps it from recovering.
        auto* used_weapon = sead::DynamicCast<uking::act::Weapon>(mActor);
        if (used_weapon && used_weapon->mChemicalEnergy) {
            uking::act::consumeChemicalEnergyOnUse(used_weapon->mChemicalEnergy);
            if (used_weapon->mChemicalEnergy)
                used_weapon->mChemicalEnergy->mFlags |= 4;
        }
        return;
    }

    const bool should_drain = shouldDrainChemicalEnergy();
    auto* other_weapon = sead::DynamicCast<uking::act::Weapon>(mActor);
    if (should_drain) {
        if (other_weapon && other_weapon->mChemicalEnergy)
            uking::act::drainChemicalEnergy(other_weapon->mChemicalEnergy);
        return;
    }

    // The weapon is already depleted but still being used: keep it from recovering.
    if (other_weapon && other_weapon->isParentPlayer() && other_weapon->mChemicalEnergy &&
        (other_weapon->mChemicalEnergy->mFlags & 1) && other_weapon->mPendingDataSet &&
        (other_weapon->mPendingData.action == 0 || other_weapon->mPendingData.action == 2))
        other_weapon->mChemicalEnergy->mFlags |= 4;
}

}  // namespace uking::action
