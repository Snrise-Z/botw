#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

// One entry of a .blwp container loaded by PlacementMapMgr::initForestRendererFiles.
struct ForestRendererFileEntry {
    u32 size;         // 0x00
    u32 num_items;    // 0x04
    u32 name_offset;  // 0x08
    u32 _0c;          // 0x0c
};
KSYS_CHECK_SIZE_NX150(ForestRendererFileEntry, 0x10);

}  // namespace ksys::gfx
