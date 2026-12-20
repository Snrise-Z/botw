#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {

/// Layout of the sead::FrameHeap members the layout code reads when it releases the allocation of
/// a replaced pane. sead keeps the heap's direction and allocation state protected, so they are
/// described here.
class FrameHeapMembers {
public:
    u8 _0[0x90];     // 0x00
    s32 mDirection;  // 0x90
    u8 _94[0x4c];    // 0x94
    void* mHeadPtr;  // 0xe0
    void* mTailPtr;  // 0xe8
};
KSYS_CHECK_SIZE_NX150(FrameHeapMembers, 0xf0);

}  // namespace eui
