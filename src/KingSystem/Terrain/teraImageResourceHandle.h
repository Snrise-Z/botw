#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::tera {

// A handle to an image resource that is loaded through the resource system.
struct ImageResourceHandle {
    void* mUnit;   // 0x00
    u16 mFlags;    // 0x08
    u16 mId;       // 0x0a
    u32 _0c;       // 0x0c
    s32 mIndex;    // 0x10
    u8 _14[0x0c];  // 0x14
};
KSYS_CHECK_SIZE_NX150(ImageResourceHandle, 0x20);

}  // namespace ksys::tera
