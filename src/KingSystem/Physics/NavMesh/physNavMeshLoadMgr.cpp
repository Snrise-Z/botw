#include "KingSystem/Physics/NavMesh/physNavMeshLoadMgr.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <prim/seadScopedLock.h>
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/Resource/resLoadRequest.h"

namespace ksys::phys {

// NON_MATCHING: the initial zero values are materialised with the zero register instead of being
// loaded from the constant pool the original uses; the stored values are identical.
NavMeshLoadMgr::NavMeshLoadMgr() = default;

NavMeshLoadMgr::~NavMeshLoadMgr() {
    unload();
}

void NavMeshLoadMgr::load(sead::Heap* heap, const sead::SafeString& path) {
    const auto lock = sead::makeScopedLock(mCS);

    if (mEntries)
        return;

    mPath = path;

    mOriginX = 0;
    mOriginZ = 0;
    mCellSizeX = 0;
    mCellSizeZ = 0;
    mGridSizeX = 0;
    mGridSizeZ = 0;
    mGridIndexX = 0;
    mGridIndexZ = 0;

    auto* entries = new (heap, 8, std::nothrow) Entry[1];
    if (entries) {
        mNumEntries = 1;
        mEntries = entries;
    }

    res::LoadRequest request(0x10, 0, false);
    request.mRequester = "NavMeshLoadMgr";
    request.mIsOnDemandLoad = true;

    if (auto* mgr = aoc::Manager::instance())
        request.mAocFileDevice = mgr->getFileDeviceForNavMesh(mPath);

    // mNumEntries is only set together with mEntries, so the fallback is never used.
    auto* entry = mNumEntries ? mEntries : nullptr;
    entry->mHandle.load(mPath, &request, nullptr);
}

}  // namespace ksys::phys
