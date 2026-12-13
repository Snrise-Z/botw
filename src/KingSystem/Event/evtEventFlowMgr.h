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
};

}  // namespace ksys::evt
