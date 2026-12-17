#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class BaseProc;
}  // namespace ksys::act

namespace evfl {
class ActionDoneHandler;
}  // namespace evfl

namespace ksys::evt {

class Actor;
class ActorManager;
class Event;
class EventFlow;
class MovieDemoStateBase;

/// Manages the event flow objects that are currently active.
class Context {
public:
    Context(sead::Heap* heap, const BaseProcLinkForEvent& base);
    virtual ~Context();

    BaseProcLinkForEvent* getBaseProcLinkForEvent() { return &mBaseProcLinkForEvent; }

    /// Starts (@a start) or stops the current event flow and marks the context as active.
    /// Implemented by part 2.
    void startEventFlow(bool start);

    /// Loads the resources of every event in this context.
    bool loadEventResources(bool pause);

    void loadChildrenEvents();
    bool calc();
    void updateEventsStatus();
    void setFlag4();
    void setActorBeingDeleted();
    Actor* getActorByPointer(act::BaseProc* proc) const;
    Actor* getActorByName(const sead::SafeString& name, const sead::SafeString& sub_name) const;
    void callDemoFromEventFlow(const sead::SafeString& flow_name,
                               const sead::SafeString& entry_point, s32 mode,
                               evfl::ActionDoneHandler* handler);
    void setNoDeleteCurrentActor(bool no_delete);

    /// Returns the index of the event with the given flow name and entry point, or -1.
    /// Implemented by part 2.
    s32 findEventIndex(const sead::SafeString& flow_name, const sead::SafeString& entry_point);
    sead::SafeString getEventName() const;
    sead::SafeString getEntryPointName() const;

private:
    friend class Manager;

    /// Event flow loaded lazily for one of the child events referenced by the active event.
    struct ChildEventFlow {
        EventFlow* flow = nullptr;  // 0x00
        bool loaded = false;        // 0x08
    };
    static_assert(sizeof(ChildEventFlow) == 0x10);

    /// Returns the event index that is currently selected in the event stack.
    s32 getCurrentEventIndex() const {
        const s32 slot = static_cast<u32>(mCurrentEventIndex) < 8 ? mCurrentEventIndex : 0;
        return mEventIndices[slot];
    }

    /// Returns the event that is currently selected in the event stack.
    Event* getCurrentEvent() const { return mEvents.at(getCurrentEventIndex()); }

    /// Same as getCurrentEvent() but without the bounds check on the event array.
    Event* getCurrentEventUnchecked() const { return mEvents.unsafeAt(getCurrentEventIndex()); }

    sead::PtrArray<Event> mEvents{};                // 0x08
    BaseProcLinkForEvent mBaseProcLinkForEvent;     // 0x18
    u32 mState = 0;                                 // 0x1d8
    u8 _1dc[0x1e0 - 0x1dc];                         // 0x1dc
    sead::Heap* mHeap = nullptr;                    // 0x1e0
    s8 mEventIndices[8];                            // 0x1e8
    s32 mCurrentEventIndex = 0;                     // 0x1f0
    bool mEventActive = false;                      // 0x1f4
    bool mEventEnded = false;                       // 0x1f5
    bool mHasActor = false;                         // 0x1f6
    bool mIsNotEachFrame = false;                   // 0x1f7
    bool mPausesNonDemoMembers = false;             // 0x1f8
    bool mActorBeingDeleted = false;                // 0x1f9
    u8 _1fa[0x200 - 0x1fa];                         // 0x1fa
    MovieDemoStateBase* mMovieDemoState = nullptr;  // 0x200
    sead::Matrix34f mTransform;                     // 0x208
    u32 mFrame = 0;                                 // 0x238
    u8 _23c[0x240 - 0x23c];                         // 0x23c
    sead::Buffer<ChildEventFlow> mChildEventFlows;  // 0x240
    sead::Vector2f mLastPlayerPos;                  // 0x250
    sead::Vector2f mLastPlayerDir;                  // 0x258
};
KSYS_CHECK_SIZE_NX150(Context, 0x260);

}  // namespace ksys::evt
