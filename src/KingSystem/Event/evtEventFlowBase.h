#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::evt {

class Event;

/// Base class for the event objects used by the event system.
///
/// Only the parts needed by getCurrentEventForReport() are modelled so far.
class EventFlowBase {
public:
    virtual ~EventFlowBase();

    void x(bool pause);
    void exitEventMaybe();
    /// Updates the event's awareness tracking based on the event it was entered from.
    void updateAwareness(Event* prev_event);

    const sead::FixedSafeString<64>& getEventName() const { return mName; }
    const sead::FixedSafeString<128>& getEntryPointName() const { return mEntryPointName; }

protected:
    sead::Heap* mHeap;                           // 0x08
    sead::FixedSafeString<64> mName;             // 0x10
    sead::FixedSafeString<128> mEntryPointName;  // 0x68
};
KSYS_CHECK_SIZE_NX150(EventFlowBase, 0x100);

}  // namespace ksys::evt
