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
    ~DropMgr() = default;

public:
    struct Entry {
        /* 0x00 */ BaseProcLink mLink;
        /* 0x10 */ DropHandleList mHandles;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x18);

    struct EntryArray {
        EntryArray();

        /* 0x000 */ Entry mEntries[32];
    };
    KSYS_CHECK_SIZE_NX150(EntryArray, 0x300);

    bool init(s32 capacity, sead::Heap* heap);

private:
    /* 0x20 */ sead::CriticalSection mCriticalSectionA;
    /* 0x60 */ void* _60 = nullptr;
    /* 0x68 */ void* _68 = nullptr;
    /* 0x70 */ sead::CriticalSection mCriticalSectionB;
    /* 0xb0 */ EntryArray mEntries;
};

}  // namespace ksys::act
