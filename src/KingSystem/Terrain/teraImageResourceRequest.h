#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include "KingSystem/Terrain/teraImageResourceHandle.h"

namespace ksys::tera {

class ImageResource;
class ResourceHolder;
class Scene;

// A request to unload the image resources of a scene.
class ImageResourceRequest {
public:
    sead::ListNode mListNode;          // 0x00
    sead::ListNode mListNode2;         // 0x10
    s32 mState;                        // 0x20
    u8 mIndex;                         // 0x24
    u8 _25[3];                         // 0x25
    Scene* mResource;                  // 0x28
    ResourceHolder* mHolder;           // 0x30
    u16 mType;                         // 0x38
    u16 mId;                           // 0x3a
    u32 mTime;                         // 0x3c
    ImageResourceHandle mHandle;       // 0x40
    u8 _60[0x20];                      // 0x60
    ImageResource* mResidualResource;  // 0x80
};

}  // namespace ksys::tera
