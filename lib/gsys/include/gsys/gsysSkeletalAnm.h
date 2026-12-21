#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

/// The runtime data of one skeletal animation.
class SkeletalAnm {
public:
    u8 _00[0x8];              // 0x00
    sead::Buffer<u16> mData;  // 0x08
    void* _18;                // 0x18
    u8 mFlags;                // 0x20
    u8 _21[0x7];              // 0x21
};
KSYS_CHECK_SIZE_NX150(SkeletalAnm, 0x28);

}  // namespace gsys
