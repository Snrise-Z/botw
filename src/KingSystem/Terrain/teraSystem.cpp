#include "KingSystem/Terrain/teraSystem.h"

#include <algorithm>

namespace ksys::tera {

sead::ExpHeap* Core::makeHeap(u32 size, const sead::SafeString& name, sead::Heap* parent,
                              sead::Heap::HeapDirection direction) {
    const u32 allocatable = parent->getMaxAllocatableSize(8);
    return sead::ExpHeap::create(std::min(size, allocatable), name, parent, 8, direction, false);
}

void Core::releaseAllNodeGroups() {
    for (Scene& scene : mScenes)
        scene.releaseAllNodeGroups();
}

// Kept out of line because Core::releaseAllNodeGroups calls it as a separate function.
[[gnu::noinline]] void Scene::releaseAllNodeGroups() {
    for (s32 i = 0; i < mNodeGroups.size(); ++i)
        mNodeGroups[i].mData->release(this, 0xff0000);
}

}  // namespace ksys::tera
