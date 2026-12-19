#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace aal {

/// The header of an "SHST" shape set file.
struct ShapeSetupperHeader {
    char mMagic[4];  // 0x00
    u16 mEndian;     // 0x04
    u16 mVersion;    // 0x06
    u32 mCount;      // 0x08
    u32 _0c;         // 0x0c
};
KSYS_CHECK_SIZE_NX150(ShapeSetupperHeader, 0x10);

}  // namespace aal
