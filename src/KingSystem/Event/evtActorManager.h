#pragma once

#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace evfl {
struct ActionArg;
class ActionDoneHandler;
struct QueryArg;
}  // namespace evfl

namespace ksys::act {
class BaseProc;
}

namespace ksys::evt {

class Actor;
class ActorBindings;
class Event;
class EventResource;

class ActorManager {
public:
    explicit ActorManager(Event* event);
    virtual ~ActorManager();

    static void actionHandler(const evfl::ActionArg& arg, evfl::ActionDoneHandler handler);
    static int queryHandler(const evfl::QueryArg& arg);

    void allocActors(ActorBindings* bindings, sead::Heap* heap, void* arg);
    void initActors(ActorBindings* bindings);
    void reset();
    void startActors();
    void playActors();

    EventResource* getEventResource() const { return mEventResource; }
    void setEventResource(EventResource* resource) { mEventResource = resource; }

    Actor* getActorByName(const sead::SafeString& name, const sead::SafeString& sub_name) const;
    Actor* getActorByName(const sead::SafeString& name, const sead::SafeString& sub_name);
    Actor* getActorByPointer(act::BaseProc* proc) const;
    Actor* getActorByPointer(act::BaseProc* proc);

    void setNoDeleteCurrentActor(bool no_delete) { mNoDeleteCurrentActor = no_delete; }

    Event* getEvent() const { return mEvent; }

private:
    sead::PtrArray<Actor> mActors;            // 0x08
    s32 mState = 0;                           // 0x18
    Event* mEvent = nullptr;                  // 0x20
    EventResource* mEventResource = nullptr;  // 0x28
    bool mNoDeleteCurrentActor = false;       // 0x30
    void* _38 = nullptr;                      // 0x38
    s32 mNumActorsInited = 0;                 // 0x40
    s32 mNumActorsStarted = 0;                // 0x44
    sead::Vector2f _48;                       // 0x48
    sead::Vector2f _50;                       // 0x50
};
KSYS_CHECK_SIZE_NX150(ActorManager, 0x58);

}  // namespace ksys::evt
