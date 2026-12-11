#pragma once

#include <heap/seadDisposer.h>
#include <heap/seadExpHeap.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Resource/resEntryFactory.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resResourceArchive.h"
#include "KingSystem/System/OverlayArena.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

class DungeonPackMgr {
    DungeonPackMgr() = default;
    SEAD_SINGLETON_DISPOSER(DungeonPackMgr)

public:
    void makeHeap();
    void cleanupAndUnregisterFactory();
    void submitLoadPackRequest(const sead::SafeString& name);
    void waitAndSetResMgrPack();
    void setResourceMgrPack();
    bool isResReady();
    void unloadPack();
    bool startedLoadAndFailed();

private:
    ksys::res::EntryFactory<ksys::res::Archive> mArchiveFactory;
    ksys::res::Handle mPackHandle;
    sead::ExpHeap* mHeap = nullptr;
    ksys::OverlayArena* mOverlayArena = nullptr;
    bool mHasAocPack = false;
};
KSYS_CHECK_SIZE_NX150(DungeonPackMgr, 0x170);

}  // namespace uking
