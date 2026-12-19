#pragma once

#include <container/seadFreeList.h>
#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/System/actMessageReceiverPriestBossSearchSlotState.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::act {

class PriestBossMetaAIUnit;

/// Base of the Priest Boss's search behaviours. The boss distributes nine "search slots" around a
/// search point; entry actors are sent to the slots one by one, report when they arrive and then
/// fall asleep. Derived classes (PriestBossFanSearch, PriestBossPhaseSecondSearch, ...) provide the
/// actual layout of the search points.
class PriestBossSearchBase {
    SEAD_RTTI_BASE(PriestBossSearchBase)

    friend class PriestBossMetaAIUnit;

public:
    /// A search slot assignment: which slot an entry actor was sent to.
    struct Entry {
        /* 0x00 */ s16 index;
        /// The rest is only the storage the free list uses to chain free entries when the index
        /// is not meaningful, and pads the entry up to a free-list node's size.
        /* 0x02 */ u8 _02[6];
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x08);

    /// The state machine state of one search slot.
    struct SearchSlot {
        /* 0x00 */ s32 state;
        /* 0x04 */ s32 target;
        /* 0x08 */ f32 timer;
        /* 0x0c */ bool done;
    };
    KSYS_CHECK_SIZE_NX150(SearchSlot, 0x10);

    /// Describes how a slot behaves while it is in a given state. Looked up by slot state.
    struct SearchSlotStateEntry {
        SearchSlotStateEntry(void (*update_)(PriestBossSearchBase* self, s32 index), s32 target_,
                             s32 nextState_, bool canStay_, bool finished_)
            : update(update_), target(target_), nextState(nextState_), canStay(canStay_),
              finished(finished_) {}

        /// Advances the slot while it is in this state. May be null.
        void (*update)(PriestBossSearchBase* self, s32 index);
        /// The value the slot's target has to match for the slot to be considered done.
        /* 0x08 */ s32 target;
        /// The state the slot should move to when all slots are done.
        /* 0x0c */ s32 nextState;
        /// Whether the slot stays in its state until all slots are done.
        /* 0x10 */ bool canStay;
        /// Whether the slot is done for good and no longer participates in transitions.
        /* 0x11 */ bool finished;
    };
    KSYS_CHECK_SIZE_NX150(SearchSlotStateEntry, 0x18);

    /// Hands out the search slot assignments.
    class EntryPool {
    public:
        EntryPool() {
            freeList.setWork(nodes, sizeof(Entry), 9);
            entries.setBuffer(9, buffer);
        }

        sead::PtrArray<Entry> entries;
        sead::FreeList freeList;
        Entry nodes[9];
        Entry* buffer[9];
    };
    KSYS_CHECK_SIZE_NX150(EntryPool, 0xb0);

    PriestBossSearchBase();
    virtual ~PriestBossSearchBase();

    /// Returns the kind of search performed by this object. The base search has no kind.
    virtual s32 getSearchKind() const;

    /// Starts a search: assigns every slot, rebuilds the pool and records the search point.
    virtual void start(s32 arg, f32 timerDuration, f32 timerIncrement);

    /// Wires up the shared boss state and points the search at its default search point.
    void setMetaAIUnit(PriestBossMetaAIUnit* unit);

    /// Returns the state of the search slot that the given entry actor index is assigned to.
    virtual s32 getSearchSlotState(s32 index) const;

    /// Computes the search point for the given entry actor index.
    virtual void getSearchPoint(sead::Vector3f* out, s32 index) const;

    /// Advances the search slots unless the search has already finished.
    virtual void updateSlots();

    /// Handles a message sent by a search slot's entry actor.
    virtual bool onMessage(const ksys::Message& message);

    /// Rebuilds and shuffles the search slot pool.
    virtual void reset();

    /// Returns the description for the given slot state.
    virtual const SearchSlotStateEntry* getSearchSlotStateEntry(s32 state) const;

private:
    /// The bits of mFlags that are set by the decompiled code.
    SEAD_ENUM(Flag, Active, AllFinished, ResetRequested)

    void rebuildSlotPool();
    void advanceSlotStates();
    static void updateSearchSlotWaitSleep(PriestBossSearchBase* self, s32 index);
    static void updateSearchSlotTimer(PriestBossSearchBase* self, s32 index);
    __attribute__((noinline)) bool areAllSearchSlotsInStateAndDone(s32 state) const;
    bool areAllSearchSlotsFinished() const;
    bool isAnySearchSlotInState(s32 state) const;

    /// The default search point that setMetaAIUnit applies.
    static sead::Vector3f sSearchPoint;

    /* 0x08 */ SearchSlot mSlots[9];
    /* 0x98 */ f32 mSearchRadius;
    /* 0xa0 */ PriestBossMetaAIUnit* mUnit = nullptr;
    /* 0xa8 */ s32 mStartArg = 0;
    /* 0xac */ s32 mSequence = 0;
    /* 0xb0 */ EntryPool mPool;
    /* 0x160 */ sead::Vector3f mSearchPoint;
    /* 0x16c */ f32 mTimerDuration = 0;
    /* 0x170 */ f32 mTimerIncrement = 0;
    /* 0x178 */ MessageReceiverPriestBossSearchSlotState mReceiver;
    /// Reserved space between the receiver and mFlags. The constructor zeroes only the first word
    /// of it and no other code in the binary reads it, so its purpose is unknown.
    /* 0x1c8 */ u8 _1c8[8]{};
    /* 0x1d0 */ sead::BitFlag<u32> mFlags{};
    /* 0x1d4 */ s32 mSearchCount = 0;
};
KSYS_CHECK_SIZE_NX150(PriestBossSearchBase, 0x1d8);

}  // namespace uking::act
