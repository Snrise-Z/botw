#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace uking::act {

/// Manages the player's registered horses.
class HorseMgr {
    SEAD_SINGLETON_DISPOSER(HorseMgr)

public:
    /// Removes invalid entries and returns the number of registered horses that remain.
    s32 compactAndCountRegisteredHorses();
};

}  // namespace uking::act
