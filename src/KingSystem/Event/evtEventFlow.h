#pragma once

namespace ksys::evt {

class EventResource;

/// A single event flow instance that can be acquired from an EventFlowMgr.
class EventFlow {
public:
    EventResource* getResource() const { return mResource; }

private:
    EventResource* mResource = nullptr;  // 0x00
};

}  // namespace ksys::evt
