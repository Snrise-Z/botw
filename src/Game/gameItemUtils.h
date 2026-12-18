#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actInfoData.h"

namespace sead {
class Heap;
}  // namespace sead
namespace uking::act {
struct WeaponModifierInfo;
}  // namespace uking::act

namespace uking {

// 7100a91784
void loadRecipeMaterials(ksys::act::InfoData::RecipeInfo::Item* materials,
                         const sead::SafeString& actor_name);

// 7100a91e40
/// Returns how many of the material with the given name the player owns.
s32 getPorchItemCountByName(const sead::SafeString& name, bool count_equipped);

// 7100a91d4c
bool hasMaterialsForRecipe(const sead::SafeString& recipe_name);

enum class SleepAfterInit : bool {
    Yes = true,
    No = false,
};

enum class SpawnViaCarryBox : bool {
    Yes = true,
    No = false,
};

// 710073c5b4
void spawnDroppedInventoryItem(const char* name, sead::Heap* heap, int life,
                               SleepAfterInit sleep_after_init,
                               const uking::act::WeaponModifierInfo* weapon_modifiers,
                               SpawnViaCarryBox spawn_via_carry_box, float rotate_y,
                               float rotate_z);
}  // namespace uking
