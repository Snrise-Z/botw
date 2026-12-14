#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <new>
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Creates and keeps track of actors that must stay resident for the whole scene.
class ResidentActorMgr {
    SEAD_SINGLETON_DISPOSER(ResidentActorMgr)

public:
    ResidentActorMgr();

    void init(sead::Heap* heap);
    void loadByml();
    bool resIsReady() const;
    bool parseResource();
    void generateResidentActors(sead::Heap* res_heap);
    void finishLoadingResidentActors();
    bool allActorsLoaded() const;
    void sleepResidentActors();
    void wakeUpGameROMPlayer();
    bool hasLoadedResidentActors() const;
    ksys::act::BaseProc* getActorByName(const sead::SafeString& name) const;

private:
    /// A preallocated slot for a BaseProcHandle. While the slot is unused it is threaded into the
    /// pool's free list through its first word; while it is in use a BaseProcHandle is constructed
    /// in it, overwriting that word with the handle's first member.
    struct HandleNode {
        HandleNode* mNext;  // 0x00
        // The rest of the slot is only ever touched by the BaseProcHandle constructed in it.
        u8 mHandleStorage[sizeof(ksys::act::BaseProcHandle) - sizeof(HandleNode*)];  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(HandleNode, sizeof(ksys::act::BaseProcHandle));

    struct HandlePool {
        sead::PtrArray<ksys::act::BaseProcHandle> mHandles;  // 0x00
        HandleNode* mFreeList;                               // 0x10
        HandleNode* mNodes;                                  // 0x18 (start of the slot array)
        HandleNode mStorage[40];                             // 0x20
        ksys::act::BaseProcHandle* mBuffer[40];              // 0x2a0

        void init();
        ksys::act::BaseProcHandle* alloc();
        void free(ksys::act::BaseProcHandle* handle);
    };
    KSYS_CHECK_SIZE_NX150(HandlePool, 0x3e0);

    sead::Heap* mHeap = nullptr;                          // 0x20
    sead::PtrArray<ksys::act::BaseProc> mResidentActors;  // 0x28
    ksys::act::BaseProc* mResidentActorBuffer[40];        // 0x38
    HandlePool mResidentActorHandlePool;                  // 0x178
    HandlePool mOnlyResHandlePool;                        // 0x558
    ksys::res::Handle mRes;                               // 0x938
};

KSYS_CHECK_SIZE_NX150(ResidentActorMgr, 0x988);

inline void ResidentActorMgr::HandlePool::init() {
    mHandles.setBuffer(40, mBuffer);
    mFreeList = &mStorage[0];
    mNodes = &mStorage[0];
    for (s32 i = 0; i < 39; ++i)
        mStorage[i].mNext = &mStorage[i + 1];
    mStorage[39].mNext = nullptr;
}

inline ksys::act::BaseProcHandle* ResidentActorMgr::HandlePool::alloc() {
    if (mHandles.isFull())
        return nullptr;

    HandleNode* node = mFreeList;
    if (node)
        mFreeList = node->mNext;

    auto* handle = new (node) ksys::act::BaseProcHandle();
    mHandles.pushBack(handle);
    return handle;
}

inline void ResidentActorMgr::HandlePool::free(ksys::act::BaseProcHandle* handle) {
    auto* node = reinterpret_cast<HandleNode*>(handle);
    node->mNext = mFreeList;
    mFreeList = node;
}

}  // namespace uking
