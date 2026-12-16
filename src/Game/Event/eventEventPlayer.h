#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Event/evtEventFlowControl.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {
class Event;
}

namespace uking::event {

/// Implements the event flow logic of an event that was started by the event system.
class EventPlayer : public ksys::evt::EventFlowControl {
public:
    EventPlayer(sead::Heap* heap, ksys::evt::Event* event);
    ~EventPlayer() override;

    void reset() override;
    void destroy() override;
    void start() override;
    bool calc() override;
    void updateStatus() override;
    const char* getStatusStr() override;
    void init(void* arg1, void* arg2) override;

private:
    ksys::evt::Event* mEvent = nullptr;  // 0x08
    u8 _10[0x10];                        // 0x10
};
KSYS_CHECK_SIZE_NX150(EventPlayer, 0x20);

}  // namespace uking::event
