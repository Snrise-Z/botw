#pragma once
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace uking::act {
bool getDragonItemDropPosition(sead::Vector3f* target_pos, const sead::Vector3f& current_pos);

/// Returns whether the player is more than one kilometre away from Hyrule Castle.
bool isOutside1kmOfHyruleCastle();

/// Records the name of the rail the dragon at index @a dragon_idx follows once it is spawned.
void setDragonRailName(const sead::SafeString& rail_name, s32 dragon_idx);
}  // namespace uking::act
