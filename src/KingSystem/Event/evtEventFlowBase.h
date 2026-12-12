#pragma once

#include <basis/seadTypes.h>

namespace ksys::evt {

/// Abstract object that implements the actual event flow logic. It is created by the event
/// actor factory and owned by an Event.
class EventFlowBase {
public:
    virtual ~EventFlowBase() = default;

    virtual void m2() = 0;

    /// Destroys and frees the object.
    virtual void destroy() = 0;

    /// Called when the event flow should be initialised.
    virtual void m4() = 0;

    /// Called once per frame while the event is running.
    virtual bool calc() = 0;

    virtual void m6() = 0;
    virtual void m7() = 0;

    /// Called once the event metadata and resources have been loaded.
    virtual void init(void* arg1, void* arg2) = 0;

    /// Returns whether the event flow has finished running.
    virtual bool isFinished() = 0;

    /// Called when the event flow should start.
    virtual void start() = 0;

    /// Returns the name of the event that is currently being run.
    virtual const char* getEventName() = 0;

    /// Returns the current frame of the event flow.
    virtual f32 getFrame() = 0;
};

}  // namespace ksys::evt
