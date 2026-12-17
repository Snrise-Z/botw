#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::evt {

class EventFlow;

/// Manages the pool of event flow objects.
class EventFlowMgr {
public:
    explicit EventFlowMgr(sead::Heap* heap);
    virtual ~EventFlowMgr();

    EventFlow* acquireEventFlow(const sead::SafeString& event_name,
                                const sead::SafeString& entry_point_name);

    /// Unloads every event flow; when @a force is set the flows are torn down immediately.
    void unloadAll(bool force);

    /// Loads the event flow with the given name and entry point.
    EventFlow* loadSimple(const sead::SafeString& flow_name, const sead::SafeString& entry_point);

    EventFlow* load(const sead::SafeString& flow_name, const sead::SafeString& entry_point,
                    bool check_mode, bool is_resident, sead::Heap* heap);

    /// Unloads an event flow that was previously loaded.
    void unload(EventFlow* flow);

    void calc(bool force);

    /// @return whether every event flow has finished loading.
    bool areAllEventFlowsReady() const;

    /// Loads the event resource of every event flow that has one. When @a wait is set, this waits
    /// until every load has finished.
    bool loadEventResourceForAllEventFlows(bool wait);

    /// Returns whether every event flow has finished unloading.
    bool areAllEventFlowsUnloaded();

private:
    class EventFlowSet;

    /// A slot that binds an event actor to an event flow.
    struct ActorSlot {
        ActorSlot();
        ~ActorSlot();

        /// Binds the slot to @a actor.
        void assignToActor(act::Actor* actor);

        act::Actor* mActor;      // 0x00
        EventFlowSet* mFlowSet;  // 0x08
        bool mIsUsed;            // 0x10
        bool mHasTag;            // 0x11
    };
    KSYS_CHECK_SIZE_NX150(ActorSlot, 0x18);

    /// A pool of event flows that belong to a single event sequence.
    class EventFlowSet {
    public:
        EventFlowSet();

    private:
        sead::FixedSafeString<64> mName;  // 0x00
        u8 _58[0x190 - 0x58];             // 0x58
    };
    KSYS_CHECK_SIZE_NX150(EventFlowSet, 0x190);

    /// Updates the actor slots and event flow sets for the current frame.
    void updateActorSlots();

    /// Finds and assigns a free actor slot for @a actor, or returns nullptr.
    ActorSlot* findFreeActorSlot(act::Actor* actor);

    sead::Buffer<EventFlow> mEventFlows;          // 0x08
    sead::Heap* mHeap;                            // 0x18
    s32 mCalcCount;                               // 0x20
    sead::Buffer<ActorSlot> mActorSlots;          // 0x28
    sead::Buffer<ActorSlot> mEventTagSlots;       // 0x38
    sead::Buffer<EventFlowSet> mEventFlowSets4;   // 0x48
    sead::Buffer<EventFlowSet> mEventFlowSets8;   // 0x58
    sead::Buffer<EventFlowSet> mEventFlowSets16;  // 0x68
    sead::CriticalSection mCriticalSection;       // 0x78
    bool mIsUpdating;                             // 0xb8
};

}  // namespace ksys::evt
