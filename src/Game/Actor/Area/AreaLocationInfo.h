#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// A named location that an AreaLocation actor registered with the manager.
struct AreaLocationInfo {
    /* 0x000 */ sead::FixedSafeString<256> mName;
    /* 0x118 */ s32 mPriority = -1;
    /* 0x11c */ s32 mType = -1;
    /* 0x120 */ ksys::act::BaseProcLink mLink;
};
KSYS_CHECK_SIZE_NX150(AreaLocationInfo, 0x130);

/// An area actor that entered the player's area.
struct AreaEntry {
    /* 0x00 */ s32 mType = -1;
    /* 0x08 */ ksys::act::BaseProcLink mLink;
};
KSYS_CHECK_SIZE_NX150(AreaEntry, 0x18);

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
