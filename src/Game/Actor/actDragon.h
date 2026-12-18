#pragma once
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace uking::act {
bool getDragonItemDropPosition(sead::Vector3f* target_pos, const sead::Vector3f& current_pos);

/// Returns whether the player is more than one kilometre away from Hyrule Castle.
bool isOutside1kmOfHyruleCastle();

/// Forwards @a name to one of three static objects of 0x58 bytes, selected by @a dragon_idx.
/// Both the name and the meaning of those objects are guesses: this function has not been
/// decompiled yet and only its signature (and that the objects are dispatched through a virtual
/// function) is known.
void setDragonRailName(const sead::SafeString& name, s32 dragon_idx);
}  // namespace uking::act
