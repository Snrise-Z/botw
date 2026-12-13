#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

/// The battle tension state forwarded to BattleBgmGroup::setBattleTensionState.
struct BattleTensionState {
    /// Sum of the rank-weighted scores of the tracked enemies.
    /* 0x00 */ u32 tension;
    /// Sum of the per-category enemy counters.
    /* 0x04 */ u32 enemy_level;
    /// Number of registered enemies near the player that have flag 2 bit 25 set.
    /* 0x08 */ s32 nearby_enemy_count;
    /// Set while a battle is in progress.
    /* 0x0c */ bool flag_a;
    /// Whether any enemy is currently registered.
    /* 0x0d */ bool flag_b;
    /// Whether a powerful enemy (Assassin/Lynel) was seen.
    /* 0x0e */ bool flag_c;
    /// Whether a Guardian Mini was seen.
    /* 0x0f */ bool flag_d;
};
KSYS_CHECK_SIZE_NX150(BattleTensionState, 0x10);

}  // namespace ksys::snd
