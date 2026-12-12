#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking::act {

/// Manages the horses that the player has registered.
// TODO: incomplete. Only the functions needed so far are declared.
class HorseMgr {
    SEAD_SINGLETON_DISPOSER(HorseMgr)
public:
    /// Removes dead horse entries and returns the number of dead horses that remain.
    s32 compactAndCountDeadHorseEntries();

    /// Removes invalid entries and returns the number of registered horses that remain.
    s32 compactAndCountRegisteredHorses();
};

}  // namespace uking::act
