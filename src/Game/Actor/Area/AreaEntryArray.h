#pragma once

#include "Game/Actor/Area/AreaEntry.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Initializes a fixed pool of area entries. Defined out of line so the manager's constructor can
/// call the shared helper.
void initAreaEntryArray(AreaEntry* entries);
/// Destroys a fixed pool of area entries.
void finalizeAreaEntryArray(AreaEntry* entries);

/// The fixed pool of area entries. The storage is raw so the helpers above, rather than the
/// compiler, construct the entries.
class AreaEntryArray {
public:
    AreaEntryArray() { initAreaEntryArray(begin()); }
    ~AreaEntryArray() { finalizeAreaEntryArray(begin()); }

    AreaEntry* begin() { return reinterpret_cast<AreaEntry*>(mStorage); }
    AreaEntry* end() { return begin() + 16; }
    AreaEntry& operator[](s32 index) { return begin()[index]; }

private:
    alignas(AreaEntry) u8 mStorage[16 * sizeof(AreaEntry)];
};
KSYS_CHECK_SIZE_NX150(AreaEntryArray, 0x180);

}  // namespace uking
