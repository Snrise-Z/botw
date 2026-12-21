#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Keeps track of the horses that are eligible for an active slot and assigns at most four
/// of them to slots, giving priority to owned horses.
class WildHorseMgr {
    SEAD_SINGLETON_DISPOSER(WildHorseMgr)

public:
    WildHorseMgr() : mIsHorseLoopTargetInUse(0), mCount(0) {}

    /// A horse that wants an active slot. The AI classes that are managed here embed one of
    /// these; the manager only touches the first two bytes.
    struct Entry {
        s8 type = -1;  // 0x0: 0 = wild, 1 and 2 = owned
        s8 slot = -1;  // 0x1: active slot, or -1 if not assigned to one
    };

    /// One of the four active slots.
    struct Slot {
        Entry* entry;  // 0x0
        s8 type;       // 0x8: type of the entry occupying the slot
        s8 timer;      // 0x9
    };

    void postCalc(bool skip);

    /// Adds the entry to the request queue and returns whether it owns a movement slot.
    bool request(Entry* entry) { return request(entry, 0); }

    /// Adds the entry to the request queue with the given @a type and returns whether it owns a
    /// movement slot.
    bool request(Entry* entry, s8 type) {
        entry->type = type;

        const s32 idx = mCount++;
        if (static_cast<u32>(idx) >= 32)
            return false;

        mEntries[idx] = entry;
        if (entry->slot >= 0 && getSlot(entry->slot).entry == entry)
            return true;

        entry->slot = -1;
        return false;
    }

    /// Frees the movement slot owned by the entry.
    void release(Entry* entry) {
        if (entry->slot < 0)
            return;

        if (getSlot(entry->slot).entry == entry) {
            getSlot(entry->slot).entry = nullptr;
            getSlot(entry->slot).timer = 0;
        } else {
            entry->slot = -1;
        }
    }

    /// Tries to take the horse loop target slot, which only one horse may hold at a time.
    /// Returns whether the slot was free.
    bool tryAcquireHorseLoopTarget() { return mIsHorseLoopTargetInUse.compareExchange(0, 1); }
    /// Releases the horse loop target slot.
    void releaseHorseLoopTarget() { mIsHorseLoopTargetInUse.store(0); }

private:
    /// Returns the slot with the given index, falling back to the first slot for invalid indices.
    Slot& getSlot(s8 idx) { return mSlots[idx]; }

    // set while a horse is running the HorseLoopTargetAndWait behaviour.
    sead::Atomic<u32> mIsHorseLoopTargetInUse;  // 0x20
    // 0x24: number of entries in mEntries.
    sead::Atomic<u32> mCount;
    // 0x28
    sead::SafeArray<Slot, 4> mSlots;
    // 0x68
    sead::SafeArray<Entry*, 32> mEntries;
};
KSYS_CHECK_SIZE_NX150(WildHorseMgr, 0x168);

}  // namespace uking::act
