#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// One entry of the placement table in a .bplacement file. Both offsets are relative to the start
/// of the file.
struct PlacementEntry {
    u32 mDataOffset;  // 0x00
    u32 mNameOffset;  // 0x04
};
KSYS_CHECK_SIZE_NX150(PlacementEntry, 0x08);

}  // namespace ksys::res
