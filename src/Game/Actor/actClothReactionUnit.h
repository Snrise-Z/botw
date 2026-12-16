#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Base class for the collidables that make up a ClothReactionUnit.
/// Only the parts needed by decompiled code are declared so far; the vtable order has to match
/// the original for the virtual calls on the collidables to dispatch to the right functions.
class ClothReactionSubUnit {
public:
    virtual void activate();
    virtual void deactivate();
    virtual ~ClothReactionSubUnit();
    /// Resets the bone that this collidable follows.
    virtual void resetBone();

    /* 0x08 */ void* _8 = nullptr;
};
KSYS_CHECK_SIZE_NX150(ClothReactionSubUnit, 0x10);

/// Drives physics collidables from a set of model bones so that cloth reacts to hits, the ground,
/// walls and the player.
class ClothReactionUnit {
public:
    /* 0x00 */ void* _0 = nullptr;
    /* 0x08 */ void* _8 = nullptr;
    /* 0x10 */ ClothReactionSubUnit* mAtkCollidable = nullptr;
    /* 0x18 */ ClothReactionSubUnit* mGroundCollidable = nullptr;
    /* 0x20 */ ClothReactionSubUnit* mWallCollidable = nullptr;
    /* 0x28 */ ClothReactionSubUnit* mPlayerCollidable = nullptr;
};
KSYS_CHECK_SIZE_NX150(ClothReactionUnit, 0x30);

}  // namespace uking::act
