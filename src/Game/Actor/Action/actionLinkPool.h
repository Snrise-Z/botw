#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// A fixed pool of actor links with a pointer array of the links that are currently in use. Free
/// slots are threaded onto a free list through their first word, which is overwritten when a link
/// is constructed in the slot.
template <typename T, s32 N>
class LinkPool {
public:
    /// The storage for one link while it is unused. Only the first word (the free list link) is
    /// ever touched by the pool; it is overwritten by the link when the slot is allocated.
    struct Slot {
        Slot* mNext;
        u8 _08[sizeof(T) - sizeof(Slot*)];
    };
    KSYS_CHECK_SIZE_NX150(Slot, sizeof(T));

    LinkPool() {
        mLinks.setBuffer(N, mBuffer);
        for (s32 i = 0; i < N - 1; ++i)
            mSlots[i].mNext = &mSlots[i + 1];
        mSlots[N - 1].mNext = nullptr;
        mFreeList = &mSlots[0];
        mNodes = &mSlots[0];
    }

    sead::PtrArray<T>& links() { return mLinks; }

    /// Constructs a link in a free slot and adds it to the array, or returns nullptr if the pool
    /// is exhausted.
    T* alloc() {
        if (mLinks.isFull())
            return nullptr;

        Slot* slot = mFreeList;
        if (slot)
            mFreeList = slot->mNext;

        auto* link = new (slot) T();
        mLinks.pushBack(link);
        return link;
    }

    /// Returns @a link to the free list.
    void free(T* link) {
        auto* slot = reinterpret_cast<Slot*>(link);
        slot->mNext = mFreeList;
        mFreeList = slot;
    }

private:
    sead::PtrArray<T> mLinks;  // 0x00
    Slot* mFreeList;           // 0x10
    Slot* mNodes;              // 0x18
    Slot mSlots[N];            // 0x20
    T* mBuffer[N];
};

}  // namespace uking::action
