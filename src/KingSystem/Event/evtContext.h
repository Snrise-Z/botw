#pragma once

#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {

/// An active event context: owns the event's BaseProcLink and manages the event flow
/// objects that are currently running.
///
/// Only the parts used by Manager and Event are modelled so far.
class Context {
public:
    Context(sead::Heap* heap, BaseProcLinkForEvent& link);
    virtual ~Context();

    BaseProcLinkForEvent* getBaseProcLinkForEvent() { return &mBaseProcLinkForEvent; }

    bool calc();
    void updateEventsStatus();
    void setFlag4();
    void setNoDeleteCurrentActor(bool no_delete);
    void startEventFlow(bool start);

private:
    u8 _08[0x10];                                // 0x08
    BaseProcLinkForEvent mBaseProcLinkForEvent;  // 0x18
};

}  // namespace ksys::evt
