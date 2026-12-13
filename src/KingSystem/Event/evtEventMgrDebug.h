#pragma once

namespace sead {
class Heap;
}

namespace ksys::evt {

class EventPatroller;

/// Development tool that draws debug information about the event system.
class EventMgrDebug {
public:
    EventMgrDebug(sead::Heap* heap);
};

}  // namespace ksys::evt

namespace evt {

/// Initialises the event system debug display.
void initDebugStuff(ksys::evt::EventMgrDebug* debug);

/// Updates the event debug patroller.
void updatePatroller(ksys::evt::EventPatroller* patroller);

}  // namespace evt
