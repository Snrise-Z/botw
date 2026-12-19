#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Effect/eftVfxResource.h"

namespace xlink2 {
class UserInstance;
}

namespace ksys::eft {

/// Manages the effect resources (`.esetlist` files) that are currently loaded.
class VfxResourceMgr {
public:
    VfxResourceMgr();

    VfxResource* loadResource(sead::Heap* heap, const char* name, ksys::res::Handle* pack);

    /// Registers the resources the xlink user instance needs with the particle system.
    bool setupUserInstanceResource(sead::Heap* heap, xlink2::UserInstance* user_instance);

    bool freeResource(VfxResource* resource);

private:
    // Heaps the effect system passes in when initializing the manager.
    /* 0x0000 */ sead::Heap* mHeap = nullptr;
    /* 0x0008 */ sead::Heap* mHeap2 = nullptr;
    /* 0x0010 */ s32 mNumResources = 0;
    /* 0x0014 */ s32 mTotalBufferSize = 0;
    /* 0x0018 */ s32 mTotalHeapSize = 0;
    /* 0x0020 */ VfxResource mResources[256];
    /* 0xc820 */ sead::CriticalSection mResourceMutex;
    /* 0xc860 */ sead::CriticalSection mLoadMutex;
    /* 0xc8a0 */ sead::CriticalSection mNnMutex;
    /* 0xc8e0 */ sead::CriticalSection mUnloadMutex;
};
KSYS_CHECK_SIZE_NX150(VfxResourceMgr, 0xc920);

}  // namespace ksys::eft
