#pragma once

namespace ksys::evt {

/// Development tool that draws debug information about the event system.
class EventMgrDebug {
public:
    EventMgrDebug();
    virtual ~EventMgrDebug() = default;
};

}  // namespace ksys::evt

namespace evt {

/// Initialises the event system debug display.
void initDebugStuff(ksys::evt::EventMgrDebug* debug);

}  // namespace evt
