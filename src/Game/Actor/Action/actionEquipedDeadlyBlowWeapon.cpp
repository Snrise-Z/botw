#include "Game/Actor/Action/actionEquipedDeadlyBlowWeapon.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actWeapon.h"
#include "Game/Actor/actWeaponChemicalEnergy.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {
/// Received when the weapon's chemical energy has to be consumed as part of its "deadly blow"
/// action.
constexpr u32 cConsumeChemicalEnergyMessageType = 0x080000e0;
}  // namespace

EquipedDeadlyBlowWeapon::EquipedDeadlyBlowWeapon(const InitArg& arg) : EquipedAction(arg) {}

EquipedDeadlyBlowWeapon::~EquipedDeadlyBlowWeapon() = default;

bool EquipedDeadlyBlowWeapon::init_(sead::Heap* heap) {
    return EquipedAction::init_(heap);
}

void EquipedDeadlyBlowWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    EquipedAction::enter_(params);
}

void EquipedDeadlyBlowWeapon::leave_() {
    EquipedAction::leave_();
}

void EquipedDeadlyBlowWeapon::loadParams_() {
    EquipedAction::loadParams_();
}

void EquipedDeadlyBlowWeapon::calc_() {
    EquipedAction::calc_();

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(mActor);
    if (weapon && weapon->isParentPlayer() && weapon->mPendingDataSet &&
        (weapon->mPendingData.action == 0 || weapon->mPendingData.action == 2)) {
        // Drain only while the weapon is usable and not already depleted.
        if (!weapon->hasChemicalEnergyForUse() && weapon->mChemicalEnergy &&
            !(weapon->mChemicalEnergy->mFlags & 1))
            uking::act::drainChemicalEnergy(weapon->mChemicalEnergy);

        if (weapon->mChemicalEnergy)
            weapon->mChemicalEnergy->mFlags |= 4;
    }
}

bool EquipedDeadlyBlowWeapon::handleMessage_(const ksys::Message& message) {
    const ksys::Message* msg = &message;
#ifdef MATCHING_HACK_NX_CLANG
    // The original null-checks the message even though it is passed by reference; clang assumes
    // references are never null and would elide the check.
    asm("" : "+r"(msg));
#endif
    if (!msg)
        return false;

    if (msg->getBrokerId() != u32(-1))
        return false;

    if (msg->getType().value != cConsumeChemicalEnergyMessageType)
        return false;

    auto* weapon = sead::DynamicCast<uking::act::Weapon>(mActor);
    if (!weapon)
        return false;

    if (weapon->mChemicalEnergy)
        uking::act::consumeChemicalEnergyOnUse(weapon->mChemicalEnergy);

    return true;
}

}  // namespace uking::action
