#include "KingSystem/Effect/eftVfxResourceMgr.h"

#include <cstring>

#include <gsys/gsysParticleMgr.h>
#include <nn/vfx/vfx_Resource.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2UserInstance.h>

#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resResourceMgrTask.h"

namespace ksys::eft {

namespace {

// The particle manager owns the nn::vfx system that effect resources are registered in.
nn::vfx::System* getNnVfxSystem() {
    return gsys::ParticleMgr::instance()->getNnVfxSystem();
}

// The resource table of the nn::vfx system; slot 10 holds the resource shared by effect sets.
nn::vfx::Resource* getSharedNnVfxResource(nn::vfx::System* nn_system) {
    nn::vfx::Resource* const resource = nn_system->GetResource(10);
    return resource != nullptr && resource->IsValid() ? resource : nullptr;
}

}  // namespace

// NON_MATCHING: the compiler constructs the resource array with a byte-offset induction variable
// and groups the scalar member stores differently; the construction order and behaviour are
// identical.
VfxResourceMgr::VfxResourceMgr() {}

// NON_MATCHING: register allocation differs and the free-slot scan keeps a pointer to the first
// element of each pair instead of the second; the same slots are scanned in the same order.
VfxResource* VfxResourceMgr::loadResource(sead::Heap* heap, const char* name,
                                          ksys::res::Handle* pack) {
    sead::FormatFixedSafeString<128> path("Effect/%s.esetlist", name);

    if (res::ResourceMgrTask::instance()->getResourceSize(path, nullptr) == 0)
        return nullptr;

    mLoadMutex.lock();
    if (!heap)
        heap = System::instance()->mHeap;

    mResourceMutex.lock();

    for (s32 i = 0; i < 256; ++i) {
        VfxResource& resource = mResources[i];
        if (resource.mRefCount == 0)
            continue;
        if (strcmp(resource.mName.cstr(), name) != 0)
            continue;

        ++resource.mRefCount;
        System::instance()->debugLog("VfxResourceMgr::loadResource: addRef(%d) [%s] \n",
                                     resource.mRefCount, name);
        mResourceMutex.unlock();
        mLoadMutex.unlock();
        return &resource;
    }

    mResourceMutex.unlock();
    mResourceMutex.lock();

    // Slots 0-9 are reserved by the nn::vfx system, so the effect slots start at index 10.
    VfxResource* resource = nullptr;
    for (s32 i = 10; i < 256; i += 2) {
        if (mResources[i].mRefCount == 0) {
            resource = &mResources[i];
            break;
        }
        if (mResources[i + 1].mRefCount == 0) {
            resource = &mResources[i + 1];
            break;
        }
    }

    if (!resource) {
        mResourceMutex.unlock();
        System::instance()->debugLog("ERROR : VfxResourceMgr::loadResource: FAILED [%s]\n", name);
    } else {
        resource->mRefCount = 1;
        mResourceMutex.unlock();

        nn::vfx::Resource* nn_resource = nullptr;
        if (resource->mId != 0)
            nn_resource = getSharedNnVfxResource(getNnVfxSystem());

        if (!resource->loadResource(name, pack)) {
            mResourceMutex.lock();
            --resource->mRefCount;
            mResourceMutex.unlock();
            System::instance()->debugLog("ERROR : VfxResourceMgr::loadResource: FAILED [%s]\n",
                                         name);
            resource = nullptr;
        } else {
            mNnMutex.lock();
            resource->entryResource(heap, name, nn_resource);
            mNnMutex.unlock();

            mResourceMutex.lock();
            mTotalBufferSize += resource->mBufferSize;
            mTotalHeapSize += resource->mHeapSize;
            ++mNumResources;
            mResourceMutex.unlock();

            System::instance()->debugLog(
                "VfxResourceMgr::loadResource: OK(%d) [%s](id:%d resNum:%d mem:%4.2f)\n",
                resource->mRefCount, name, resource->mId, mNumResources,
                static_cast<f32>(mTotalHeapSize) / 1024.0f / 1024.0f);
        }
    }

    mLoadMutex.unlock();
    return resource;
}

// Registers the xlink user instance's resources while holding the nn::vfx mutex.
bool VfxResourceMgr::setupUserInstanceResource(sead::Heap* heap,
                                               xlink2::UserInstance* user_instance) {
    mNnMutex.lock();
    user_instance->setupResource(heap);
    mNnMutex.unlock();
    return true;
}

// NON_MATCHING: register allocation differs, and the empty-string singleton is addressed relative
// to this module instead of through the original's fixed low address; same behaviour.
bool VfxResourceMgr::freeResource(VfxResource* resource) {
    mResourceMutex.lock();

    if (!resource) {
        mResourceMutex.unlock();
        System::instance()->debugLog("ERROR : VfxResourceMgr::freeResource: FAILED [%s]\n",
                                     sead::SafeString::cEmptyString.cstr());
        return false;
    }

    bool result = true;
    if (resource->mRefCount == 1 && resource->mUseCount != 0) {
        System::instance()->debugLog(
            "VfxResourceMgr::freeResource: FAILED resourve use.[%s(ref:%d)]\n",
            resource->mName.cstr(), resource->mUseCount);
        result = false;
    } else {
        const s32 buffer_size = resource->mBufferSize;
        const s32 heap_size = resource->mHeapSize;

        mNnMutex.lock();
        const bool unloaded = resource->free();
        mNnMutex.unlock();

        if (unloaded) {
            --mNumResources;
            mTotalBufferSize -= buffer_size;
            mTotalHeapSize -= heap_size;
            System::instance()->debugLog(
                "VfxResourceMgr::freeResource: Unload OK [%s](id:%d resNum:%d mem:%4.2f)\n",
                resource->mName.cstr(), resource->mId, mNumResources,
                static_cast<f32>(mTotalHeapSize) / 1024.0f / 1024.0f);
        } else {
            System::instance()->debugLog("VfxResourceMgr::freeResource: ref(%d) [%s](id:%d)\n",
                                         resource->mRefCount, resource->mName.cstr(),
                                         resource->mId);
        }
    }

    mResourceMutex.unlock();
    return result;
}

}  // namespace ksys::eft
