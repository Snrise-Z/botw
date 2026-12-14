#pragma once

#include <basis/seadTypes.h>

namespace aal {

struct AudioMetaEntry;

/// Marker lookup table of an audio asset.
class MarkerInfo {
public:
    /// Marker entry at `index`, or null when the table is empty.
    AudioMetaEntry* getMetaData(int index) const;
    /// Name of the marker at `index` (into the asset's string table).
    const char* getName(int index) const;
    /// Start position of the marker at `index`.
    u32 getStartPos(int index) const;

    u32 mCount;                // 0x00
    u32 _04;                   // 0x04
    AudioMetaEntry* mEntries;  // 0x08
    const char* mStringTable;  // 0x10
};

}  // namespace aal
