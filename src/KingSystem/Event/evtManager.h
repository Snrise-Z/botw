#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtIEventCallback.h"
#include "KingSystem/Event/evtManagerResource.h"
#include "KingSystem/Event/evtPendingEventList.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
class BaseProc;
class BaseProcLink;
class PlayerLink;
}  // namespace ksys::act

namespace uking::act {
class ICamera;
}

namespace uking {
class SaveSystem;
}

namespace ksys {
struct MesTransceiverId;
}  // namespace ksys

namespace ksys::evt {

class ActionContext;
class ActorFactory;
class Context;
class Event;
class EventFlow;
class EventFlowMgr;
class EventMgrDebug;
class EventPatroller;
class EventSysActors;
class EventTimelineClipTable;
class EventXlinkInfo;
class Metadata;

/// Builds the event name and the event flow path for the active event.
void getActiveEventFlowPath(act::Actor* actor, sead::BufferedSafeString* event_name,
                            sead::BufferedSafeString* flow_path);

/// Builds the resource path of the event flow for the active event.
void getActiveEventFlowPath(act::Actor* actor, sead::BufferedSafeString* flow_path);

// TODO
class Manager : public IEventCallback, public ksys::ActorMessageTransceiver::IHandler {
    SEAD_SINGLETON_DISPOSER(Manager)
    Manager();
    virtual ~Manager();

public:
    /// A slot that records whether an actor has been assigned to the event system.
    struct ActorEventState {
        act::BaseProcLink mLink;  // 0x00
        bool mActive = false;     // 0x10
        void* _18 = nullptr;      // 0x18
        void* _20;                // 0x20
        void* _28 = nullptr;      // 0x28
        void* _30;                // 0x30
        void* _38 = nullptr;      // 0x38
        void* _40;                // 0x40
        void* _48 = nullptr;      // 0x48
        void* _50;                // 0x50
    };
    KSYS_CHECK_SIZE_NX150(ActorEventState, 0x58);

    void init(sead::Heap* heap, sead::Heap* debug_heap);

    Event* getActiveEvent() const;
    /// Identical to getActiveEvent(); the compiler emitted a second copy of the getter that the
    /// event flag helpers below use. Kept separate so it does not change overload resolution.
    Event* getActiveEventForEventSystem() const;
    /// Returns the XLink user information of the event that is currently selected, if any.
    EventXlinkInfo* getActiveEventXlinkInfo() const;
    bool hasActiveEvent() const;

    /// Returns the active event context, or nullptr if no event is active.
    Context* getActiveContext() const { return mActiveContext; }

    /// Returns whether the active event uses the timeline flow.
    bool isActiveEventTimeline() const;

    /// Returns the proc link of the active event's "Argument" actor, or that of its "Current"
    /// actor if there is no argument actor.
    act::BaseProcLink* getActiveEventActorLink();

    /// Returns whether the active event flow's name and entry point match the given names.
    /// An empty entry point matches any entry point.
    bool isActiveEventNameEqualTo(const sead::SafeString& event_name,
                                  const sead::SafeString& entry_point) const;
    /// Returns whether the active event matches the event of @a link.
    bool isActiveEventNameEqualTo(const BaseProcLinkForEvent* link) const;

    /// Loads the event flow and its child event flow that are used when the scene changes.
    void loadSceneChangeEventFlow(const sead::SafeString& flow_name,
                                  const sead::SafeString& entry_point);

    /// Marks @a actor as being deleted on every context except the active one.
    void setActorBeingDeletedOnContexts(act::Actor* actor);

    /// Hardcoded checks used to decide whether an actor should be kept alive during an event
    /// (korok stone actors, Ganon and the bowling minigame).
    bool someWeirdHardcodedCheck_KorokOrGanonOrBowling(act::Actor* actor);

    /// Returns whether the event manager is currently running an event.
    bool isRunning() const;

    /// Writes the name of the active event flow and its entry point, if any.
    bool getActiveEventName(const char** name, const char** entry_point, act::Actor* actor);

    /// Returns the message transceiver of the event manager, used to send event messages.
    MesTransceiverId* getMsgTransceiverId() const { return mTransceiver.getId(); }

    void patrolPreCalc();
    void calc();
    void processPendingEvents();
    void initBeforeStageGen();
    void initBeforeStageGenB();
    void residentMgrFinish();
    void resumeResidentEvents() { mResidentFlags &= ~2u; }
    bool isEventStartableAir(const BaseProcLinkForEvent* link);
    /// Returns whether the event @a link refers to is marked as startable in the air in its event
    /// info, without taking the player's state into account.
    bool isEventStartableAirFlag(const BaseProcLinkForEvent* link);
    /// Stub that only exists in the original binary; it is called with its result ignored and
    /// always returns false.
    bool stubbedRet0() const;
    void stubbed();

    sead::Heap* getEventHeap() const { return mEventHeap; }

    /// Returns the link of the player actor, or nullptr if there is no player.
    act::PlayerLink* getPlayerLink() const { return mPlayerLink; }

    ActorFactory* getActorFactory() const { return mActorFactory; }
    void setActorFactory(ActorFactory* factory) { mActorFactory = factory; }

    EventSysActors* getEventSysActors() const { return mEventSysActors; }

    EventFlowMgr* getEventFlowMgr() const { return mEventFlowMgr; }

    void incrementAliveEventFlowCount();
    void decrementAliveEventFlowCount();

    u32 getFlags() const { return mFlags; }
    u32 getFlags2() const { return mFlags2; }

    /// Marks whether a player action is waiting for an event to start.
    void setEventStartWaitActive(bool active) {
        mFlags = (mFlags & ~1u) | static_cast<u32>(active);
    }

    bool callEvent(const Metadata& metadata, act::Actor* actor = nullptr,
                   void* user_data = nullptr);
    /// Starts the event described by @a metadata with @a actor as its starter. The original binary
    /// stubs this variant out; the demo-calling AI roots still use it.
    bool callEventMaybe(const Metadata& metadata, act::Actor* actor);
    bool callEvent(CallArg* arg);
    /// Handles the event call messages that the resident events send to the manager. This is the
    /// body of the message handler override; it takes the message by pointer because the original
    /// checks it for null.
    bool handleEventMessage(const ksys::Message* message);
    bool doCallEvent(const CallArg& arg, int* out);

    /// Destroys every pending event and marks the pending list as cleared.
    void clearAllPendingEvents();

    /// Sets the manager flags that mark the event system as fully initialised.
    void setFlags1000();

    /// Loads the events listed in Event/ResidentEvent.byml.
    void loadResidentEvents(sead::Heap* heap);
    bool finishedLoadingResidentData();
    bool eventResidentMgrFinished();

    /// Returns the BaseProcLink of the actor named @a actor_name (and @a instance_name) in the
    /// active event, or nullptr if there is no such actor.
    act::BaseProcLink* getBaseProcLinkFromActiveEvent(const sead::SafeString& actor_name,
                                                      const sead::SafeString& instance_name);

    /// Returns the actor that started the active event, or the actor @a actor if it is a starter.
    act::Actor* getStarterActor(act::Actor* actor = nullptr);

    /// Returns the BaseProc link of @a actor in the active event, or the link of the active event
    /// if @a actor is null or is not part of any event.
    act::BaseProcLink* getBaseProcLinkForActorOrActiveLink(act::Actor* actor);

    /// Returns true if the active event's name and entry point match both given names.
    bool checkActiveContextEventName(const sead::SafeString& event_name,
                                     const sead::SafeString& entry_point);

    /// Copies the entry point name of the active event into @a out.
    bool getEventEntryPointName(sead::BufferedSafeString* out);

    /// Returns whether the active event requested its own cancellation.
    bool checkEventCancel();

    /// Returns whether the active event is about to be cancelled.
    /// The body (at 0x7100db2480) has not been decompiled yet; only its signature is known.
    bool checkJustBeforeEventCancel();

    void setNoDeleteCurrentActor(bool no_delete);

    uking::act::ICamera* getCamera() const { return mCamera; }
    bool isCameraSuspended() const { return mCameraSuspended; }

    /// Enables or disables reset mode: no event flow is started while it is set.
    void setIsResetting(bool resetting) { mIsResetting = resetting; }

    /// Stops the timeline clip at @a clip_index, if there is one.
    void endClip(s32 clip_index);

    f32 getClipElapsedTime(s32 clip_index) const;

private:
    friend class Context;
    friend class uking::SaveSystem;

    void handleAck(const ksys::MessageAck& ack) override;
    int handleMessage(const ksys::Message& message) override;

    // 0x38
    ksys::ActorMessageTransceiver mTransceiver;
    // 0x90
    sead::CriticalSection mPendingEventsLock;
    // 0xd0
    PendingEventList mPendingEvents;
    // 0x1d100
    uking::act::ICamera* mCamera = nullptr;
    // 0x1d108
    act::PlayerLink* mPlayerLink = nullptr;
    // 0x1d110
    EventMgrDebug* mEventMgrDebug = nullptr;
    // 0x1d118
    bool mCameraSuspended = false;
    // 0x1d120
    EventPatroller* mPatroller = nullptr;
    // 0x1d128
    bool _1d128 = false;
    // 0x1d129
    bool mEventEnded = false;
    bool _1d12a = false;
    /// Set while a reset is running so that no event flow is started.
    bool mIsResetting = false;  // 0x1d12b
    // 0x1d12c
    bool _1d12c = false;
    u8 _1d12d[3];
    // 0x1d130
    sead::CriticalSection mContextLock;
    // 0x1d170
    u32 mAliveEventFlowCount = 0;
    u32 mFlags2 = 0;
    // 0x1d178
    bool _1d178 = false;
    u8 _1d179[7];
    // 0x1d180
    sead::Heap* mEventHeap = nullptr;
    // 0x1d188
    ManagerResource mResource;
    // 0x1d190
    sead::Vector3f _1d190;
    u8 _1d19c = 0;
    s32 _1d1a0 = 0;
    sead::Vector3f _1d1a4;
    u32 mResidentFlags = 0;
    u32 _1d1b4 = 0;
    // 0x1d1b8
    Context* mContexts[0x20];
    Context* mActiveContext = nullptr;
    Context* mActiveContext2 = nullptr;
    // 0x1d2c8
    ActorFactory* mActorFactory = nullptr;
    // 0x1d2d0
    EventTimelineClipTable* mEventTimelineClipTable = nullptr;
    // 0x1d2d8
    ActionContext* mActionContexts = nullptr;
    // 0x1d2e0
    EventFlowMgr* mEventFlowMgr = nullptr;
    // 0x1d2e8
    ActorEventState* _1d2e8 = nullptr;
    // 0x1d2f0
    u32 _1d2f0 = 0;
    // 0x1d2f4
    u32 mFlags = 0;
    // 0x1d2f8
    s32 mNoActiveEventFrameCount = 0;
    // 0x1d2fc
    u32 _1d2fc = 0;
    // 0x1d300
    sead::FixedSafeString<96> _1d300;
    // 0x1d378
    EventSysActors* mEventSysActors = nullptr;
    // 0x1d380
    sead::FixedSafeString<64> mActiveEventFlowName;
    // 0x1d3d8
    s32 _1d3d8;
    // 0x1d3dc
    u32 _1d3dc;
    // 0x1d3e0
    sead::SafeArray<EventFlow*, 2> mSceneChangeEventFlows{};
    // 0x1d3f0
    f32 _1d3f0;
    // 0x1d3f4
    u32 _1d3f4;
    // 0x1d3f8
    f32 _1d3f8;
    // 0x1d400
    sead::FixedSafeString<32> mSceneChangeEventFlowName;
};
KSYS_CHECK_SIZE_NX150(Manager, 0x1d438);

/// Unloads the event flows that were loaded by the manager.
void unloadEventFlows(Manager* manager);

}  // namespace ksys::evt
