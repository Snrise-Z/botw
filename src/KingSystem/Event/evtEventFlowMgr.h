#pragma once

#include <prim/seadSafeString.h>

namespace ksys::evt {

class EventFlow;

/// Manages the pool of event flow objects.
class EventFlowMgr {
public:
    EventFlow* acquireEventFlow(const sead::SafeString& event_name,
                                const sead::SafeString& entry_point_name);
    void calc(bool x);
    void unloadAll(bool x);

    /// Loads the event flow with the given name and entry point.
    EventFlow* loadSimple(const sead::SafeString& flow_name, const sead::SafeString& entry_point);

    /// Unloads an event flow that was previously loaded.
    void unload(EventFlow* flow);
};

}  // namespace ksys::evt
