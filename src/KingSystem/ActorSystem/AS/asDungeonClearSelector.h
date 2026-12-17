#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/AS/asSelector.h"
#include "KingSystem/GameData/gdtManager.h"

namespace ksys::as {

/// Selector that dispatches on whether the current dungeon has been cleared.
class DungeonClearSelector : public Selector {
    SEAD_RTTI_OVERRIDE(DungeonClearSelector, Selector)
public:
    DungeonClearSelector(const InitArg& arg, s32 index, res::ASResource* resource);
    ~DungeonClearSelector() override;

    static DungeonClearSelector* make(const InitArg& arg, s32 value, res::ASResource* resource);

    s32 select() override;

private:
    /// Index of the clear flag that determines the selected child, or -1 if it is unknown.
    s32 mClearFlagIndex = -1;  // 0x18
    /// Name of the clear flag, used to look up the event flag in the game data.
    sead::FixedSafeString<128> mClearFlagName;  // 0x20
    /// Slot for the game data manager's reinitialization signal.
    gdt::Manager::ReinitSignal::Slot mReinitSlot;  // 0xb8
};
KSYS_CHECK_SIZE_NX150(DungeonClearSelector, 0x128);

}  // namespace ksys::as
