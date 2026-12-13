#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actDropHandleList.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class DropMgr {
    SEAD_SINGLETON_DISPOSER(DropMgr)
    DropMgr() = default;
    __attribute__((always_inline)) inline ~DropMgr();

public:
    struct Entry {
        /* 0x00 */ BaseProcLink mLink;
        /* 0x10 */ DropHandleList mHandles;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x18);

    struct EntryArray {
        EntryArray();
        ~EntryArray();

        /* 0x000 */ Entry mEntries[32];
    };
    KSYS_CHECK_SIZE_NX150(EntryArray, 0x300);

    bool init(s32 capacity, sead::Heap* heap);

    /// Returns a handle list node to the manager's free list.
    void freeNode(DropHandleList::Node* node);

private:
    /* 0x20 */ sead::CriticalSection mCriticalSectionA;
    /* 0x60 */ void* mFreeListHead = nullptr;
    /* 0x68 */ u8* mPoolBase = nullptr;
    /* 0x70 */ sead::CriticalSection mCriticalSectionB;
    /* 0xb0 */ EntryArray mEntries;
};

__attribute__((always_inline)) inline DropMgr::~DropMgr() {
#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 32; ++i)
        mEntries.mEntries[i].mHandles.~DropHandleList();

    delete[] mPoolBase;
    mFreeListHead = nullptr;
    mPoolBase = nullptr;
}

}  // namespace ksys::act
