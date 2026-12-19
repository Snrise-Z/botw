#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::map {

/// Diagnostic counters written by PlacementTree::checkSpawnStuff. Callers ignore them; the type
/// only has to have the right size and passing convention.
struct SpawnStats {
    /// Objects that were collected into one of the traverse result arrays.
    s32 mNumAdded;  // 0x00
    /// Objects whose actor flag is not set, so the requested flag mask did not select them.
    s32 mNumFlagMaskMiss;  // 0x04
    /// Objects that were skipped because their generation group is not ready yet.
    s32 mNumSkippedForGenGroup;  // 0x08
    /// Objects handled by the dragon placement check.
    s32 mNumDragon;  // 0x0c
    /// Objects that were filtered out by the traverse flag mask.
    s32 mNumFiltered;  // 0x10
    /// Actors that were spawned directly.
    s32 mNumSpawned;  // 0x14
};
KSYS_CHECK_SIZE_NX150(SpawnStats, 0x18);

}  // namespace ksys::map
