#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventFlow.h"

namespace ksys::evt {

Event* sCurrentEvent = nullptr;
EventFlow* sCurrentEventFlow = nullptr;

Event::Event(const InitArg&) {}

// NON_MATCHING: the compiler materialises the addresses of the static guard variables differently
// (an extra address computation); the instruction sequence is otherwise equivalent.
const char* getCurrentEventForReport() {
    if (sCurrentEventFlow) {
        static sead::FixedSafeString<128> event_flow_info;
        event_flow_info.format("[evt:%s<%s>]", sCurrentEventFlow->getEventName().cstr(),
                               sCurrentEventFlow->getEntryPointName().cstr());
        return event_flow_info.cstr();
    }

    if (sCurrentEvent) {
        static sead::FixedSafeString<128> event_info;
        event_info.format("[evt:%s<%s>]", sCurrentEvent->getEventName().cstr(),
                          sCurrentEvent->getEntryPointName().cstr());
        return event_info.cstr();
    }

    return "[evt ファイル不明]";
}

}  // namespace ksys::evt
