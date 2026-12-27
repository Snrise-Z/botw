#include "Game/Actor/AI/behaviorWeaponChemicalReset.h"

#include "Game/Actor/actCombatActor.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorWeapons.h"

namespace uking::behavior {

WeaponChemicalReset::WeaponChemicalReset(const InitArg& arg) : Behavior(arg) {}

WeaponChemicalReset::~WeaponChemicalReset() = default;

bool WeaponChemicalReset::init_(sead::Heap* heap) {
    return true;
}

// NON_MATCHING: the reset request occupies a different stack slot in the same frame.
void WeaponChemicalReset::enter() {
    auto* actor = sead::DynamicCast<uking::act::CombatActor>(mActor);
    if (!actor)
        return;

    const s32 num_slots = actor->getWeapons()->getNumSlots();
    const s32 reset_request = 2;
    for (s32 slot = 0; slot < num_slots; ++slot) {
        auto* equipped = actor->getWeapons()->getEquippedWeapon(slot);
        if (auto* weapon = sead::DynamicCast<uking::act::Weapon>(equipped))
            weapon->setChemicalRequest(reset_request);
    }
}

void WeaponChemicalReset::calc() {}

void WeaponChemicalReset::leave() {}

void WeaponChemicalReset::loadParams() {}

}  // namespace uking::behavior
