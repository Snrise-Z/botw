#pragma once

#include <basis/seadTypes.h>

namespace ksys::evt {

/// Object that implements the actual event flow logic. It is created by the event actor factory
/// and owned by an Event.
class EventFlowControl {
public:
    virtual ~EventFlowControl() = default;

    /// Cleans up the control before the event flow is destroyed.
    virtual void reset() = 0;

    /// Destroys and frees the object.
    virtual void destroy() = 0;

    /// Starts the event flow (e.g. starts the movie or the flowchart).
    virtual void start() = 0;

    /// Called once per frame while the event is running.
    virtual bool calc() = 0;

    /// Updates the status string that is reported for the event.
    virtual void updateStatus() = 0;

    /// Returns the event's status string.
    virtual const char* getStatusStr() = 0;

    /// Called once the event metadata and resources have been loaded.
    virtual void init(void* arg1, void* arg2) = 0;
};

}  // namespace ksys::evt
