#pragma once

#include <evfl/Flowchart.h>
#include "KingSystem/Event/evtEvent.h"

namespace ksys::evt {

/// Event that runs an event flowchart.
class EventFlowchart : public Event {
public:
    EventFlowchart(const InitArg& arg) : Event(arg), mOwner(nullptr) {}
    virtual ~EventFlowchart();

private:
    evfl::FlowchartContext mFlowchartContext;  // 0x620
    void* mOwner;                              // 0x6b0
};
KSYS_CHECK_SIZE_NX150(EventFlowchart, 0x6b8);

}  // namespace ksys::evt
