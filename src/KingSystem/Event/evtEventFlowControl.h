#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys::evt {

/// Object that implements the actual event flow logic. It is created by the event actor factory
/// and owned by an Event.
class EventFlowControl {
    SEAD_RTTI_BASE(EventFlowControl)

public:
    virtual ~EventFlowControl() = default;

    /// Starts the event flow (e.g. starts the movie or the flowchart).
    virtual void start() = 0;

    /// Called once per frame while the event is running.
    virtual bool calc() = 0;

    /// Updates the status string that is reported for the event.
    virtual void updateStatus() = 0;

    /// Returns the event's status string.
    virtual const char* getStatusStr() = 0;

    /// Called once the event metadata and resources have been loaded.
    /// @param meta_data_pack  the built event metadata pack
    /// @param link            the event's BaseProcLinkForEvent (gives access to its metadata)
    virtual void init(void* meta_data_pack, void* link) = 0;

    /// Cleans up the control before the event flow is destroyed.
    virtual void reset() = 0;

    /// Destroys and frees the object.
    virtual void destroy() = 0;
};

}  // namespace ksys::evt
