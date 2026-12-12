#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// Base class for the event and event flow objects used by the event system.
///
/// Only the parts needed by getCurrentEventForReport() are modelled so far.
class EventFlowBase {
public:
    virtual ~EventFlowBase();

    const sead::FixedSafeString<64>& getEventName() const { return mName; }
    const sead::FixedSafeString<128>& getEntryPointName() const { return mEntryPointName; }

protected:
    u8 _08[0x10 - 0x08];                         // 0x08
    sead::FixedSafeString<64> mName;             // 0x10
    sead::FixedSafeString<128> mEntryPointName;  // 0x68
};
KSYS_CHECK_SIZE_NX150(EventFlowBase, 0x100);

class EventFlow : public EventFlowBase {
public:
    EventFlow();
    virtual ~EventFlow();
};

}  // namespace ksys::evt
