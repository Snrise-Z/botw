#pragma once

#include <prim/seadBitFlag.h>

#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actSiteBossChildActors.h"

namespace uking::act {

/// One of the four Divine Beast bosses or one of the bosses faced in the sword trials.
class SiteBoss : public Enemy {
    SEAD_RTTI_OVERRIDE(SiteBoss, Enemy)

private:
    /* 0x14c8 */ u8 _14c8[0x1558 - 0x14c8];

public:
    /// Stops the electric shock effect currently playing on the boss's damage status. Not
    /// decompiled yet; its body (0x71002d28bc) is laid out between the other SiteBoss methods.
    void stopElectricShockEffect();

    /// State flags used by the site boss AIs. Bits 0 and 4 control the weapon's chemical effect,
    /// bit 5 the shield's. Bit 18 is cleared while the sword boss is in its tornado state.
    /* 0x1558 */ sead::BitFlag32 mFlags;

private:
    /* 0x155c */ u8 _155c[0x1560 - 0x155c];

public:
    /// The boss's child device actors.
    /* 0x1560 */ SiteBossChildActors mChildActors;
};

}  // namespace uking::act
