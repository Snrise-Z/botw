#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include "KingSystem/Terrain/teraImageResourceHandle.h"

namespace ksys::tera {

class ResourceHolder;

// A residual image resource that is unloaded asynchronously.
class ImageResource {
public:
    sead::ListNode mListNode;     // 0x00
    sead::ListNode mListNode2;    // 0x10
    ImageResourceHandle mHandle;  // 0x20
    u8 _30[0x10];                 // 0x30
    ResourceHolder* mHolder;      // 0x40
    u8 mField48[0x08];            // 0x48
    u8 _50[0x40];                 // 0x50
    void* mNext;                  // 0x90
    void* mPrev;                  // 0x98
};

}  // namespace ksys::tera
