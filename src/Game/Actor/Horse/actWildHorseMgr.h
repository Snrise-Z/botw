#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <thread/seadAtomic.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Limits how many wild horses may be moving at the same time: a horse AI has to be granted
/// one of the manager's movement slots before it is allowed to switch to its move action.
class WildHorseMgr {
    SEAD_SINGLETON_DISPOSER(WildHorseMgr)
public:
    /// A wild horse AI's request for a movement slot.
    struct Entry {
        // 0x0
        s8 type = -1;
        // 0x1
        s8 slot = -1;
    };

    /// Adds the entry to the request queue and returns whether it owns a movement slot.
    bool request(Entry* entry) {
        entry->type = 0;

        const s32 idx = mNumQueued++;
        if (static_cast<u32>(idx) >= 32)
            return false;

        mQueue[idx] = entry;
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
            getSlot(entry->slot).countdown = 0;
        } else {
            entry->slot = -1;
        }
    }

private:
    struct Slot {
        Entry* entry{};  // 0x0
        u8 _8;           // 0x8
        u8 countdown{};  // 0x9
        u8 _a[6];        // 0xa
    };
    KSYS_CHECK_SIZE_NX150(Slot, 0x10);

    /// Returns the slot with the given index, falling back to the first slot for invalid indices.
    Slot& getSlot(s8 idx) { return mSlots[static_cast<u8>(idx) < 4 ? idx : 0]; }

    // 0x20 (not touched by the AI code)
    u32 _20{};
    sead::Atomic<u32> mNumQueued{};  // 0x24
    Slot mSlots[4];                  // 0x28
    Entry* mQueue[32];               // 0x68
};
KSYS_CHECK_SIZE_NX150(WildHorseMgr, 0x168);

}  // namespace uking::act
