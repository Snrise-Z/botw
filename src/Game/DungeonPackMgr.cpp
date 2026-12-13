#include "Game/DungeonPackMgr.h"

#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resSystem.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(DungeonPackMgr)

void DungeonPackMgr::cleanupAndUnregisterFactory() {
    if (mOverlayArena) {
        delete mOverlayArena;
        mOverlayArena = nullptr;
    }
    if (mHeap) {
        mHeap->destroy();
        mHeap = nullptr;
    }
    ksys::res::unregisterEntryFactory(&mArchiveFactory);
}

void DungeonPackMgr::submitLoadPackRequest(const sead::SafeString& name) {
    sead::FixedSafeString<128> path;
    path.format("Pack/%s.pack", name.cstr());

    ksys::res::LoadRequest request;
    request.mRequester = "DungeonPackMgr";
    request.mHasHandle = true;
    request.mDeferUnload = false;
    request.mArena = mOverlayArena;

    if (auto* aoc_mgr = ksys::aoc::Manager::instance()) {
        auto* file_device = aoc_mgr->getFileDeviceForDungeonPack(path);
        request.mAocFileDevice = file_device;
        mHasAocPack = file_device != nullptr;
    }

    mPackHandle.requestLoad(path, &request, nullptr);
}

void DungeonPackMgr::waitAndSetResMgrPack() {
    mPackHandle.waitForReady();
    setResourceMgrPack();
}

void DungeonPackMgr::setResourceMgrPack() {
    mPackHandle.parseResource(nullptr);
    if (!mPackHandle.isSuccess())
        return;

    ksys::res::setResourceMgrPack(&mPackHandle);

    if (mHasAocPack) {
        if (auto* aoc_mgr = ksys::aoc::Manager::instance())
            aoc_mgr->registerAocPack(&mPackHandle);
    }
}

bool DungeonPackMgr::isResReady() {
    return mPackHandle.isReadyOrNeedsParse();
}

void DungeonPackMgr::unloadPack() {
    ksys::res::setResourceMgrPack(nullptr);

    if (auto* aoc_mgr = ksys::aoc::Manager::instance())
        aoc_mgr->registerAocPack(nullptr);

    mPackHandle.requestUnload();
}

bool DungeonPackMgr::startedLoadAndFailed() {
    return mPackHandle.requestedLoad();
}

}  // namespace uking
