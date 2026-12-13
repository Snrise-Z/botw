#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

class Actor;
class EventFlow;

/// An event that is loaded while the game is running.
class ResidentEvent {
public:
    ResidentEvent();
    ~ResidentEvent();

    /// Sets up the event from its flow name and entry point, then loads it.
    void initWithName(act::Actor* actor, const sead::SafeString& name,
                      const sead::SafeString& entry_point);
    void initWithEvent(act::Actor* actor, const Metadata* metadata);
    void initWithEvent_(act::Actor* actor, const Metadata* metadata);

    bool callEvent(bool async);
    bool sendMessageToEventMgrActor(act::Actor* actor);
    bool loadEvent();
    void unloadEvent();

    bool isLoaded() const { return mFlow != nullptr; }

private:
    BaseProcLinkForEvent mBase;  // 0x00
    EventFlow* mFlow;            // 0x1c0
    act::Actor* mActor;          // 0x1c8
};
KSYS_CHECK_SIZE_NX150(ResidentEvent, 0x1d0);

}  // namespace ksys::evt
