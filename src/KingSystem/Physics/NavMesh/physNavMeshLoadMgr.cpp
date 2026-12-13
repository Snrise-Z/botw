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

// NON_MATCHING: the compiler guards the load call by testing the entry pointer, while the original
// tests the state flag and performs the call with a null handle in the (never taken) failure case.
void NavMeshLoadMgr::load(sead::Heap* heap, const sead::SafeString& path) {
    const auto lock = sead::makeScopedLock(mCS);

    if (mEntries)
        return;

    mPath = path;

    _170 = 0;
    _178 = 0;
    _180 = 0;
    _188 = 0;
    _18c = 0;

    auto* entries = new (heap, 8, std::nothrow) Entry[1];
    if (entries) {
        mState = 1;
        mEntries = entries;
    }

    res::LoadRequest request(0x10, 0, false);
    request.mRequester = "NavMeshLoadMgr";
    request.mIsOnDemandLoad = true;

    if (auto* mgr = aoc::Manager::instance())
        request.mAocFileDevice = mgr->getFileDeviceForNavMesh(mPath);

    if (mEntries)
        mEntries->mHandle.load(mPath, &request, nullptr);
}

}  // namespace ksys::phys
