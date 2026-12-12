#pragma once

#include <prim/seadSafeString.h>
#include <resource/seadResource.h>

#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::vfx {
class Resource;
class System;
}  // namespace nn::vfx

namespace ksys::eft {

class VfxResourceMgr;

/// A single loaded `.esetlist` effect resource.
class VfxResource {
public:
    VfxResource()
        : mId(0), mRefCount(0), mUseCount(0), mBufferSize(0), mHeapSize(0), mResource(nullptr) {}

    bool loadResource(const char* name, ksys::res::Handle* pack);
    bool entryResource(sead::Heap* heap, const char* name, nn::vfx::Resource* resource);
    bool free();

private:
    friend class VfxResourceMgr;

    /* 0x00 */ u32 mId;
    /* 0x04 */ u32 mRefCount;
    /* 0x08 */ u32 mUseCount;
    /* 0x0c */ u32 mBufferSize;
    /* 0x10 */ u32 mHeapSize;
    /* 0x18 */ sead::DirectResource* mResource;
    /* 0x20 */ sead::FixedSafeString<64> mName;
    /* 0x78 */ ksys::res::ResDerived mHandle;
};
KSYS_CHECK_SIZE_NX150(VfxResource, 0xc8);

}  // namespace ksys::eft
