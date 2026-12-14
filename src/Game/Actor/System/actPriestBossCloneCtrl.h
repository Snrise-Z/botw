#pragma once

#include <container/seadFreeList.h>
#include <container/seadPtrArray.h>
#include <container/seadRingBuffer.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/System/actMessageReceiverPriestBossCloneCtrl.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::act {

class PriestBossMetaAIUnit;

/// Controls the shadow clones of the Priest Boss during the phases that use them.
class PriestBossCloneCtrl {
    SEAD_RTTI_BASE(PriestBossCloneCtrl)
public:
    /// A request that is queued by a clone and processed by calc().
    struct Request {
        Request() {
            type = 0;
            isDone = 0;
            link.reset();
        }
        ~Request() { link.reset(); }

        /// The kind of warp request (see the message commands handled by handleMessage()).
        /* 0x00 */ s32 type;
        /// The actor that the warp refers to.
        /* 0x08 */ ksys::act::BaseProcLink link;
        /* 0x18 */ u8 isDone;
    };
    KSYS_CHECK_SIZE_NX150(Request, 0x20);

    /// Tracks an entry actor that has been warped on behalf of a request.
    struct Entry {
        /// The entry actor's index, or -1 while the entry is unused.
        /* 0x00 */ s32 index;
        /* 0x04 */ u8 isDone;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x08);

    /// Pool that hands out the entries recorded by warpSleepingEntryActorToLinkedActor().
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

    /// The configuration that start() applies.
    struct StartArg {
        /* 0x00 */ PriestBossMetaAIUnit* unit = nullptr;
        /* 0x08 */ f32 timerDuration = 0;
        /* 0x0c */ s16 sleepCount = 0;
        /* 0x0e */ u8 timerElapsed = 0;
    };
    KSYS_CHECK_SIZE_NX150(StartArg, 0x10);

    PriestBossCloneCtrl();
    ~PriestBossCloneCtrl();

    void start(const StartArg& arg);
    void calc();
    void reset();
    bool handleMessage(const ksys::Message& message);

private:
    SEAD_ENUM(Flag, TimerDone)

    void updateTimer();
    void resetWhenAllDone();
    void warpSleepingEntryActors(Request& request);
    void warpSleepingEntryActorToLinkedActor(Request& request);

    /* 0x08 */ PriestBossMetaAIUnit* mUnit = nullptr;
    /* 0x10 */ s32 mState = 1;
    /* 0x14 */ f32 mTimerDuration = -1.0f;
    /* 0x18 */ f32 mTimer = 0;
    /* 0x1c */ s16 mSleepCount = 1;
    /* 0x1e */ s16 mPendingCount = 0;
    /* 0x20 */ sead::FixedRingBuffer<Request, 6> mRequests;
    /* 0xf8 */ EntryPool mPool;
    /* 0x1a8 */ MessageReceiverPriestBossCloneCtrl mReceiver;
    /* 0x200 */ sead::BitFlag<u32> mFlags;
};
KSYS_CHECK_SIZE_NX150(PriestBossCloneCtrl, 0x208);

}  // namespace uking::act
