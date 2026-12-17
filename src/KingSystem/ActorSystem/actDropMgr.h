#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actDropHandleList.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {
struct DropTable;
}  // namespace uking::act

namespace ksys::act {

class Actor;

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

    /// Creates the drops for the specified actor.
    void createDrops(Actor* actor, s32 type);

    /// Creates the drops listed in the specified table. If @a handles is not null, the created
    /// actors are tracked with it; otherwise they are created as regular actors.
    void createDropsWithTable(Actor* actor, DropHandleList* handles, uking::act::DropTable* table);

    /// Creates the drops for @a actor, tracking the created actors with a handle list.
    /// Returns false if the actor must not drop anything or already has a drop entry.
    bool createDropsWithHandles(Actor* actor);

    /// Returns whether the drop entry for @a actor has no pending drop actors yet, or true if the
    /// actor has no drop entry at all.
    bool isReadyToCreateDrops(Actor* actor);

    /// Returns a handle list node to the manager's free list.
    void freeNode(DropHandleList::Node* node);

private:
    /// Acquires an empty drop entry for @a actor and returns its handle list, clearing any stale
    /// list. Returns null if the actor already has an entry or every entry is in use.
    DropHandleList* acquireHandlesForActor(Actor* actor);

    /* 0x20 */ sead::CriticalSection mCriticalSectionA;
    /* 0x60 */ DropHandleList::Node* mFreeListHead = nullptr;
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
