#pragma once

#include <basis/seadTypes.h>

#include "Game/Event/eventEventPlayer.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {
class Event;
}

namespace uking::event {

/// Runs an event flow chart.
class EventPlayerFlowchart : public EventPlayer {
public:
    EventPlayerFlowchart(sead::Heap* heap, ksys::evt::Event* event);
    ~EventPlayerFlowchart() override;

private:
    u8 _20[0x3e0 - 0x20];
};
KSYS_CHECK_SIZE_NX150(EventPlayerFlowchart, 0x3e0);

}  // namespace uking::event
