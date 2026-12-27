#pragma once
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actEnemy.h"

namespace uking::act {
bool getDragonItemDropPosition(sead::Vector3f* target_pos, const sead::Vector3f& current_pos);

/// Returns whether the player is more than one kilometre away from Hyrule Castle.
bool isOutside1kmOfHyruleCastle();

/// Forwards @a name to one of three static objects of 0x58 bytes, selected by @a dragon_idx.
/// Both the name and the meaning of those objects are guesses: this function has not been
/// decompiled yet and only its signature (and that the objects are dispatched through a virtual
/// function) is known.
void setDragonRailName(const sead::SafeString& name, s32 dragon_idx);

/// The dragon actor ("Enemy_Dragon_*"). Only the parts used by the decompiled code are declared
/// here; the class as a whole has not been decompiled yet.
class Dragon : public Enemy {
    SEAD_RTTI_OVERRIDE(Dragon, Enemy)
public:
    /// Returns whether any of the dragon's grudge flags ("GrudgeAlive") is set.
    /// The body (0x710000fe10) has not been decompiled yet; only its signature is known.
    bool isGrudgeAlive() const;

    /// Length of the displacement recorded by the dragon's bone movement update.
    f32 getBoneMoveDeltaLength() const;
    /// Uses the first axis of the cached pose if the position has not changed.
    void calcFacingDir(sead::Vector3f* dir) const;
};

}  // namespace uking::act
