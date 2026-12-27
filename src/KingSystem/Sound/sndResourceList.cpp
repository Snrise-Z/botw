#include "KingSystem/Sound/sndResourceList.h"

#include "KingSystem/Resource/resHandle.h"

namespace ksys::snd {

ResourceList::~ResourceList() {
    mHandles.freeBuffer();
}

void ResourceList::allocHandles(s32 count, sead::Heap* heap) {
    mHandles.tryAllocBuffer(count, heap);
}

}  // namespace ksys::snd
