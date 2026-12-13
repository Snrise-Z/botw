#pragma once

#include <heap/seadDisposer.h>

namespace sead {
class Heap;
}

namespace uking::event {

/// Manages event flow during normal gameplay. Only the parts used by the root task are modelled.
class EventMgr {
    SEAD_SINGLETON_DISPOSER(EventMgr)
public:
    EventMgr();
    virtual ~EventMgr();

    void init(sead::Heap* heap);
};

}  // namespace uking::event
