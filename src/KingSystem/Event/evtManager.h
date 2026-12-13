#pragma once

#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
class BaseProcLink;
}  // namespace ksys::act

namespace uking::act {
class ICamera;
}

namespace ksys {
struct MesTransceiverId;
}  // namespace ksys

namespace ksys::evt {

class Event;
class EventFlowMgr;
class Metadata;
class ActorFactory;

/// Builds the event name and the event flow path for the active event.
void getActiveEventFlowPath(act::Actor* actor, sead::BufferedSafeString* event_name,
                            sead::BufferedSafeString* flow_path);

/// Builds the resource path of the event flow for the active event.
void getActiveEventFlowPath(act::Actor* actor, sead::BufferedSafeString* flow_path);

// TODO
class Manager {
    SEAD_SINGLETON_DISPOSER(Manager)
    Manager();
    virtual ~Manager();

public:
    /// Arguments used to set up an event's BaseProcLinkForEvent.
    struct CallArg {
        sead::Matrix34f mTransform;  // 0x00
        u8 _30 = 0;                  // 0x30
        u8 _31 = 0;                  // 0x31
        u8 _32 = 0;                  // 0x32
        u8 _33 = 0;                  // 0x33
        const Metadata* mMetadata;   // 0x38
        void* _40;                   // 0x40
        act::Actor* mActor;          // 0x48
    };

    void init(sead::Heap* heap);

    Event* getActiveEvent() const;
    bool hasActiveEvent() const;
    // TODO: guessed name for the auto-named EventMgr::__auto4 (0x7100db19dc); decompilers should
    // pick the canonical name.
    bool isRunning() const;

    /// Writes the name of the active event flow and its entry point, if any.
    bool getActiveEventName(const char** name, const char** entry_point, act::Actor* actor);

    /// Returns the message transceiver of the event manager, used to send event messages.
    MesTransceiverId* getMsgTransceiverId() const { return mMsgTransceiverId; }

    sead::Heap* getEventHeap() const { return mEventHeap; }

    ActorFactory* getActorFactory() const { return mActorFactory; }
    void setActorFactory(ActorFactory* factory) { mActorFactory = factory; }

    EventFlowMgr* getEventFlowMgr() const { return mEventFlowMgr; }

    void incrementAliveEventFlowCount();
    void decrementAliveEventFlowCount();

    u32 getFlags() const { return mFlags; }

    bool callEvent(const Metadata& metadata, act::Actor* actor = nullptr, void* x = nullptr);
    bool callEvent(CallArg* arg);

    /// Returns the BaseProcLink of the actor named @a actor_name (and @a instance_name) in the
    /// active event, or nullptr if there is no such actor.
    act::BaseProcLink* getBaseProcLinkFromActiveEvent(const sead::SafeString& actor_name,
                                                      const sead::SafeString& instance_name);

    /// Returns the actor that started the active event, or the actor @a actor if it is a starter.
    act::Actor* getStarterActor(act::Actor* actor = nullptr);

    uking::act::ICamera* getCamera() const { return mCamera; }
    bool isCameraSuspended() const { return mCameraSuspended; }

    f32 getClipElapsedTime(s32 clip_index) const;

private:
    friend class Context;

    u8 _28[0x20];                                    // 0x28
    MesTransceiverId* mMsgTransceiverId;             // 0x48
    u8 _50[0x1d100 - 0x50];                          // 0x50
    uking::act::ICamera* mCamera = nullptr;          // 0x1d100
    u8 _1d108[0x10];                                 // 0x1d108
    bool mCameraSuspended = false;                   // 0x1d118
    u8 _1d119[0x1d129 - 0x1d119];                    // 0x1d119
    bool mEventEnded = false;                        // 0x1d129
    u8 _1d12a[0x1d180 - 0x1d12a];                    // 0x1d12a
    sead::Heap* mEventHeap;                          // 0x1d180
    u8 _1d188[0x1d2c8 - 0x1d188];                    // 0x1d188
    ActorFactory* mActorFactory = nullptr;           // 0x1d2c8
    u8 _1d2d0[0x1d2e0 - 0x1d2d0];                    // 0x1d2d0
    EventFlowMgr* mEventFlowMgr = nullptr;           // 0x1d2e0
    u8 _1d2e8[0x1d2f4 - 0x1d2e8];                    // 0x1d2e8
    u32 mFlags = 0;                                  // 0x1d2f4
    u8 _1d2f8[0x1d380 - 0x1d2f8];                    // 0x1d2f8
    sead::FixedSafeString<64> mActiveEventFlowName;  // 0x1d380
};

/// Unloads the event flows that were loaded by the manager.
void unloadEventFlows(Manager* manager);

}  // namespace ksys::evt
