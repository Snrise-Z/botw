#include "KingSystem/Effect/eftVfxResource.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resUnit.h"

namespace ksys::eft {

// NON_MATCHING: ResourceUnit::getHeap() is not inlined here (it is out of line in this fork), so
// an extra call is emitted instead of the direct load of the resource unit's heap; logic is
// identical. The rest of the function only differs in register allocation.
bool VfxResource::loadResource(const char* name, ksys::res::Handle* pack) {
    ksys::res::LoadRequest request;
    request.mLoadDataAlignment = 0x4000;
    request.mRequester = name;
    request.mPackHandle = pack;

    if (*name != '\0') {
        sead::FormatFixedSafeString<128> path("Effect/%s.esetlist", name);

        auto* resource = sead::DynamicCast<sead::DirectResource>(mHandle.load(path, &request));
        if (resource) {
            mResource = resource;
            mBufferSize = resource->getBufferSize();
            mHeapSize = mHandle.getUnit()->getHeap()->getSize();
        } else {
            mResource = nullptr;
        }

        if (mResource) {
            System::instance()->debugLog("VfxResource::loadResource: Load(%d) [%s]\n", mRefCount,
                                         name);
            return true;
        }

        System::instance()->debugLog("ERROR : VfxResource::loadResource[%s] file not found.", name);
    }

    return false;
}

}  // namespace ksys::eft
