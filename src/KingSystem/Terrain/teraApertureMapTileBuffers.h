#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Terrain/teraApertureMapAttribute.h"
#include "KingSystem/Terrain/teraApertureMapVertex.h"

namespace ksys::tera {

/// Holds the source and destination buffers of a tile column of an aperture map.
struct ApertureMapTileBuffers {
    void* _0;                          // 0x00
    ApertureMapVertex* mSrcVertex;     // 0x08
    ApertureMapAttribute* mSrcAttrib;  // 0x10
    u8* mSrcFlags;                     // 0x18
    ApertureMapVertex* mDstVertex;     // 0x20
    ApertureMapAttribute* mDstAttrib;  // 0x28
    u8* mDstFlags;                     // 0x30
};

}  // namespace ksys::tera
