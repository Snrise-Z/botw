#pragma once

#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Map/mapActorPreLoadTask.h"
#include "KingSystem/Map/mapActorPreLoadTaskMgr.h"
#include "KingSystem/Utils/Thread/Task.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::map {

/// Manages the preloading of actor resources needed by other systems (e.g. drops).
class ActorPreLoadMgr : public ActorPreLoadTaskMgr {
    SEAD_SINGLETON_DISPOSER(ActorPreLoadMgr)
public:
    [[gnu::noinline]] ActorPreLoadMgr();
    ~ActorPreLoadMgr();

    /// A set of actor names that an owner wants preloaded.
    class Request {
    public:
        static constexpr s32 cNumNames = 16;

        Request*& nextFree() { return *reinterpret_cast<Request**>(&mOwner); }

        void* mOwner = nullptr;                               // 0x00
        sead::SafeArray<sead::SafeString, cNumNames> mNames;  // 0x08
        s16 mNumNames = 0;                                    // 0x108
        bool mLocked = false;                                 // 0x10a
    };
    KSYS_CHECK_SIZE_NX150(Request, 0x110);

    /// Adds @a name to @a request if it is not already present.
    void preloadActorMaybe(Request* request, const sead::SafeString& name);
    /// Allocates a task for @a name and submits it, or bumps the refcount of an existing one.
    void makeTaskMaybe(const sead::SafeString& name);

    /// Returns an unused preload request owned by @a actor, or nullptr if the pool is exhausted.
    Request* allocRequest(ksys::act::Actor* actor);
    /// Releases the preload request owned by @a actor.
    void resetRequest(ksys::act::Actor* actor);

private:
    static constexpr s32 cNumTasks = 1024;
    static constexpr s32 cNumRequests = 512;

    /// Fixed-size pool of preallocated actor preload tasks. Unused slots are threaded into a
    /// free list through their first word (the task's vtable slot).
    struct TaskSlot {
        alignas(ActorPreLoadTask) u8 mData[sizeof(ActorPreLoadTask)];

        ActorPreLoadTask*& nextFree() { return *reinterpret_cast<ActorPreLoadTask**>(mData); }
    };

    class TaskPool {
    public:
        TaskPool() {
            TaskSlot* slots = mSlotsStorage;
            mFreeList = reinterpret_cast<ActorPreLoadTask*>(slots);
            for (s32 i = 0; i < cNumTasks - 1; ++i)
                slots[i].nextFree() = reinterpret_cast<ActorPreLoadTask*>(&slots[i + 1]);
            slots[cNumTasks - 1].nextFree() = nullptr;
            mSlots = reinterpret_cast<ActorPreLoadTask*>(slots);

            mTasks.setBuffer(cNumTasks, mTaskPtrs);
        }

        ActorPreLoadTask* alloc() {
            ActorPreLoadTask* slot = mFreeList;
            if (slot)
                mFreeList = *reinterpret_cast<ActorPreLoadTask**>(slot);
            return slot;
        }

        sead::PtrArray<ActorPreLoadTask> mTasks;  // 0x00

    private:
        ActorPreLoadTask* mFreeList = nullptr;   // 0x10
        ActorPreLoadTask* mSlots = nullptr;      // 0x18
        TaskSlot mSlotsStorage[cNumTasks];       // 0x20
        ActorPreLoadTask* mTaskPtrs[cNumTasks];  // 0x2c2020
    };

    /// Fixed-size pool of preallocated preload requests. Unused slots are threaded into a free
    /// list through the owner pointer.
    class RequestPool {
    public:
        RequestPool() {
            Request* slots = reinterpret_cast<Request*>(mStorage);
            mFreeList = slots;
            for (s32 i = 0; i < cNumRequests - 1; ++i)
                slots[i].nextFree() = slots + i + 1;
            slots[cNumRequests - 1].nextFree() = nullptr;
            mSlots = slots;

            mRequests.setBuffer(cNumRequests, mRequestPtrs);
        }

        Request* alloc() {
            Request* slot = mFreeList;
            if (slot)
                mFreeList = slot->nextFree();
            return slot;
        }

        sead::PtrArray<Request> mRequests;  // 0x00

    private:
        Request* mFreeList = nullptr;                                  // 0x10
        Request* mSlots = nullptr;                                     // 0x18
        alignas(Request) u8 mStorage[sizeof(Request) * cNumRequests];  // 0x20
        Request* mRequestPtrs[cNumRequests];                           // 0x2c2020
    };

    bool runTask(void* arg);
    void taskPostRunCallback(TaskPostRunResult* result, const TaskPostRunContext& context);

    TaskPool mTaskPool;                                                // 0x20
    sead::CriticalSection mCS;                                         // 0x2c4040
    RequestPool mRequestPool;                                          // 0x2c4080
    ksys::TaskDelegateT<ActorPreLoadMgr> mRunTaskDelegate;             // 0x2e70a0
    ksys::TaskPostRunCallbackT<ActorPreLoadMgr> mTaskPostRunCallback;  // 0x2e70c0
};
KSYS_CHECK_SIZE_NX150(ActorPreLoadMgr, 0x2e70e0);

}  // namespace ksys::map
