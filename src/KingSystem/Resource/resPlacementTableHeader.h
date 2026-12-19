#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::res {

/// The header of the placement table in a .bplacement file.
struct PlacementTableHeader {
    u8 _00[8];             // 0x00
    s8 mNumEntries;        // 0x08
    u8 _09[3];             // 0x09
    s32 mNameTableOffset;  // 0x0c
};
KSYS_CHECK_SIZE_NX150(PlacementTableHeader, 0x10);

}  // namespace ksys::res
