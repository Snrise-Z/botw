#pragma once

#include <prim/seadSafeString.h>
#include <resource/seadResource.h>

#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::eft {

/// A single loaded `.esetlist` effect resource.
class VfxResource {
public:
    bool loadResource(const char* name, ksys::res::Handle* pack);

private:
    /* 0x00 */ u32 mId = 0;
    /* 0x04 */ u32 mRefCount = 0;
    /* 0x08 */ u32 mUseCount = 0;
    /* 0x0c */ u32 mBufferSize = 0;
    /* 0x10 */ u32 mHeapSize = 0;
    /* 0x18 */ sead::DirectResource* mResource = nullptr;
    /* 0x20 */ sead::FixedSafeString<64> mName;
    /* 0x78 */ ksys::res::ResDerived mHandle;
};
KSYS_CHECK_SIZE_NX150(VfxResource, 0xc8);

}  // namespace ksys::eft
