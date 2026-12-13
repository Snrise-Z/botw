#pragma once

#include <prim/seadSafeString.h>

namespace ksys::evt {

class EventFlow;

/// Manages the event flow resources used by events.
class EventFlowMgr {
public:
    /// Loads the event flow with the given name and entry point.
    EventFlow* loadSimple(const sead::SafeString& flow_name, const sead::SafeString& entry_point);

    /// Unloads an event flow that was previously loaded.
    void unload(EventFlow* flow);
};

}  // namespace ksys::evt
