#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

/// The runtime data of one skeletal animation.
class SkeletalAnm {
public:
    u8 _00[0x10];     // 0x00
    void* mResource;  // 0x10
    u8 _18[0x8];      // 0x18
    u8 mFlags;        // 0x20
    u8 _21[0x7];      // 0x21
};
KSYS_CHECK_SIZE_NX150(SkeletalAnm, 0x28);

}  // namespace gsys
