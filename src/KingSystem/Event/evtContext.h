#pragma once

#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// Manages the event flow objects that are currently active.
///
/// Only the parts that are needed by Manager are modelled so far.
class Context {
public:
    Context();
    virtual ~Context();

    BaseProcLinkForEvent* getBaseProcLinkForEvent() { return &mBaseProcLinkForEvent; }

    void startEventFlow(bool start);

private:
    u8 _08[0x10];                                // 0x08
    BaseProcLinkForEvent mBaseProcLinkForEvent;  // 0x18
};

}  // namespace ksys::evt
