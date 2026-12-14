#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

// Header of the .blwp containers loaded by PlacementMapMgr::initForestRendererFiles.
struct ForestRendererFileHeader {
    char magic[4];          // 0x00
    u8 version;             // 0x04
    u8 flag;                // 0x05
    u16 _06;                // 0x06
    u32 endian;             // 0x08
    u32 data_size;          // 0x0c
    u32 data;               // 0x10 (start of the big-endian payload)
    u32 num_entries;        // 0x14
    u32 name_table_offset;  // 0x18
    u32 _1c;                // 0x1c
};
KSYS_CHECK_SIZE_NX150(ForestRendererFileHeader, 0x20);

}  // namespace ksys::gfx
