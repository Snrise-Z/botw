#pragma once

#include "Game/Actor/actCombatActor.h"

namespace uking::act {

/// The player actor used to render the player in the pause menu and in other UI (the "UI player").
/// Only the members that are needed by already decompiled code are declared.
class PauseMenuPlayer : public CombatActor {
    SEAD_RTTI_OVERRIDE(PauseMenuPlayer, CombatActor)
public:
    /// Zeroes the item damage resistance levels.
    void clearItemResistLevels();

    // The members of the base classes between 0xb90 and 0xc34 have not been decompiled yet.
    u8 _b90[0xa4];  // 0xb90

    /// Nonzero while the UI player is in item hold mode; also selects the yaw angle used by
    /// setupPlayerActorEquipment.
    u8 mItemHoldMode;  // 0xc34
    /// Set while the player is out of stamina (copied from the real player).
    u8 mStaminaExhausted;  // 0xc35
    u8 _c36[2];            // 0xc36
    /// Index of the inventory item the UI player is currently grabbing.
    u32 mGrabbedItemIndex;  // 0xc38

    /// Fire resistance level granted by items.
    u32 mHotResistLevel;  // 0xc3c
    /// Cold resistance level granted by items.
    u32 mColdResistLevel;  // 0xc40
    /// Burn resistance level granted by items.
    u32 mBurnResistLevel;  // 0xc44

    u32 mChemicalState;  // 0xc48
    u8 _c4c[4];          // 0xc4c
};
KSYS_CHECK_SIZE_NX150(PauseMenuPlayer, 0xc50);

}  // namespace uking::act
