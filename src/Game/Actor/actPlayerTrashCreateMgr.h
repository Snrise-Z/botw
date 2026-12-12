#pragma once

#include <container/seadListImpl.h>
#include <heap/seadDisposer.h>
#include <new>
#include <prim/seadSafeString.h>
#include <prim/seadStringBuilder.h>
#include "Game/Actor/actPlayerCreateMgr.h"
#include "Game/Actor/actPlayerCreateTrace.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/System/StringBoard.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {
struct WeaponModifierInfo;
}

namespace uking {

// The trash counterpart of uking::act::CreatePlayerEquipActorMgr.
class CreatePlayerTrashActorMgr {
    SEAD_SINGLETON_DISPOSER(CreatePlayerTrashActorMgr)

    CreatePlayerTrashActorMgr();
    virtual ~CreatePlayerTrashActorMgr();

public:
    void init();
    void postCalc();
    void trashItem(const sead::SafeString& name, s32 life,
                   const uking::act::WeaponModifierInfo* modifier, const sead::SafeString& caller,
                   f32 offset_y, f32 offset_z);

private:
    static constexpr s32 cNumSlots = 128;

    /// A preallocated slot for a weapon actor request. While a slot is unused it is threaded
    /// into the pool's free list through its first word (which the name builder otherwise uses
    /// as the pointer to its inline buffer).
    struct Slot {
        sead::FixedStringBuilder<0x40> mName;   // 0x00
        ksys::act::BaseProcHandle mProcHandle;  // 0x50
        sead::ListNode mListNode;               // 0x60

        Slot*& nextFree() { return *reinterpret_cast<Slot**>(this); }
        const Slot* nextFree() const { return *reinterpret_cast<const Slot* const*>(this); }
    };
    KSYS_CHECK_SIZE_NX150(Slot, 0x70);

    /// Fixed-capacity pool of preallocated slots.
    class SlotPool {
    public:
        SlotPool() {
            Slot* slots = reinterpret_cast<Slot*>(mStorage);
            mFreeList = slots;
            for (s32 i = 0; i < cNumSlots - 1; ++i)
                slotAt(i)->nextFree() = slotAt(i + 1);
            slotAt(cNumSlots - 1)->nextFree() = nullptr;
            mSlots = slots;
            mCapacity = cNumSlots;
        }

        Slot* alloc() {
            Slot* slot = mFreeList;
            if (slot)
                mFreeList = slot->nextFree();
            return slot;
        }

        void free(Slot* slot) {
            slot->nextFree() = mFreeList;
            mFreeList = slot;
        }

        s32 capacity() const { return mCapacity; }

    private:
        Slot* slotAt(s32 idx) { return reinterpret_cast<Slot*>(mStorage) + idx; }

        Slot* mFreeList = nullptr;              // 0x00
        Slot* mSlots = nullptr;                 // 0x08
        s32 mCapacity = 0;                      // 0x10
        u8 mStorage[sizeof(Slot) * cNumSlots];  // 0x14
    };
    KSYS_CHECK_SIZE_NX150(SlotPool, 0x3818);

    /// The list of slots that are currently in use.
    class SlotList : public sead::ListImpl {
    public:
        void pushFront(Slot* slot) { sead::ListImpl::pushFront(&slot->mListNode); }
        void erase(Slot* slot) { sead::ListImpl::erase(&slot->mListNode); }

        s32 numUsed() const { return mCount; }

        sead::ListNode* first() const { return mStartEnd.next(); }
        sead::ListNode* endNode() const { return const_cast<sead::ListNode*>(&mStartEnd); }
        bool isEnd(const sead::ListNode* node) const { return node == &mStartEnd; }
    };
    KSYS_CHECK_SIZE_NX150(SlotList, 0x18);

    static Slot* slotFromNode(sead::ListNode* node) {
        return reinterpret_cast<Slot*>(reinterpret_cast<u8*>(node) - offsetof(Slot, mListNode));
    }

    Slot* allocSlot() {
        Slot* slot = mPool.alloc();
        if (!slot)
            return nullptr;

        new (slot) Slot;
        mUsedList.pushFront(slot);
        return slot;
    }

    Slot* recycleSlot() {
        if (mUsedList.numUsed() < 1)
            return nullptr;

        sead::ListNode* node = mUsedList.first();
        if (mUsedList.isEnd(node))
            return nullptr;

        Slot* slot = slotFromNode(node);
        if (!slot)
            return nullptr;

        mUsedList.erase(slot);
        slot->mProcHandle.deleteProc();
        mPool.free(slot);

        if (mUsedList.numUsed() >= mPool.capacity())
            return nullptr;

        return allocSlot();
    }

    void freeSlot(Slot* slot) {
        slot->mName.clear();
        mUsedList.erase(slot);
        slot->mProcHandle.deleteProc();
        mPool.free(slot);
    }

    uking::act::PlayerCreateTracer mTracer;        // 0x28
    SlotList mUsedList;                            // 0x30
    SlotPool mPool;                                // 0x48
    ksys::StringBoard mStringBoard;                // 0x3860
    u64 _3868 = 0;                                 // 0x3868
    uking::act::PlayerCreateDebugStub mDebugStub;  // 0x3870
};
KSYS_CHECK_SIZE_NX150(CreatePlayerTrashActorMgr, 0x3908);

}  // namespace uking
