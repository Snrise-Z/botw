#pragma once

#include <prim/seadBitFlag.h>

#include "Game/Actor/actEnemy.h"

namespace uking::act {

/// The final boss, Calamity Ganon ("Enemy_Ganon").
class LastBoss : public Enemy {
    SEAD_RTTI_OVERRIDE(LastBoss, Enemy)

public:
private:
    /// The remaining LastBoss members are not modelled yet; the offset is only needed so that
    /// mStateFlags lands where the LastBoss AI expects it.
    /* 0x14c8 */ u8 _14c8[0x20];

public:
    /// State flags used by the `LastBoss` AI: bit 0 is set once the fight has moved on to its
    /// second half, bit 1 enables the beam attack.
    /* 0x14e8 */ sead::BitFlag32 mStateFlags;

private:
    /* 0x14ec */ u8 _14ec[0x30];
};

}  // namespace uking::act
