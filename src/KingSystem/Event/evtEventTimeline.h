#pragma once

#include "KingSystem/Event/evtEvent.h"

namespace ksys::evt {

/// Event that plays back an event timeline.
class EventTimeline : public Event {
public:
    EventTimeline(const InitArg& arg);
    virtual ~EventTimeline();

private:
    u8 _620[0x658 - 0x620];  // 0x620
};
KSYS_CHECK_SIZE_NX150(EventTimeline, 0x658);

}  // namespace ksys::evt
