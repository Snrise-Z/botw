#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::tera {

/// One vertex of an aperture map tile. The two heights are stored as fixed-point values with
/// 13 fractional bits; copyApertureMapTileColumnClamped() saturates them back to s16.
struct ApertureMapVertex {
    struct Heights {
        s16 x;  // 0x00
        s16 y;  // 0x02
    };

    Heights mHeights;  // 0x00
    u8 _04[4];         // 0x04
    u8 mFlag;          // 0x08
    u8 _09[7];         // 0x09
    u64 _10;           // 0x10
    u32 _18;           // 0x18
    u32 _1c;           // 0x1c
};
KSYS_CHECK_SIZE_NX150(ApertureMapVertex, 0x20);

}  // namespace ksys::tera
