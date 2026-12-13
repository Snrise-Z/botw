#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Marker entry of the table referenced by AudioMetaHeader::mEntryTableOffset.
///
/// The names come from aal::MarkerInfo, which exposes the entry's name, start position and
/// metadata and uses the length to compute the marker's end position.
struct AudioMetaEntry {
    u32 mMetaData;    // 0x00
    u32 mNameOffset;  // 0x04 (offset into the string table)
    u32 mStartPos;    // 0x08
    u32 mLength;      // 0x0c
};

}  // namespace aal
