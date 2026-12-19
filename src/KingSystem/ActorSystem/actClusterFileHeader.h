#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// The header of a cluster resource ("PrOD" container).
struct ClusterFileHeader {
    char mMagic[4];        // 0x00
    u8 mVersion;           // 0x04
    u8 mFlag;              // 0x05
    u16 _06;               // 0x06
    u32 mEndian;           // 0x08
    u32 mDataSize;         // 0x0c
    u32 mData;             // 0x10 (first word of the swapped payload)
    s32 mNumClusters;      // 0x14
    u32 mNameTableOffset;  // 0x18
    u32 _1c;               // 0x1c
};
KSYS_CHECK_SIZE_NX150(ClusterFileHeader, 0x20);

}  // namespace ksys::act
