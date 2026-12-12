#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::game {

// TODO: incomplete. Only the parts needed to construct/destroy the counter and its RTTI are
// decompiled so far; the methods that use the counter's fields live at a later address.
class EventCounterBase {
    SEAD_RTTI_BASE(EventCounterBase)

public:
    EventCounterBase();
    virtual ~EventCounterBase();

private:
    sead::FixedSafeString<64> mName;  // 0x08
    sead::FixedSafeString<64> mKey;   // 0x60
    s16 mCounters[3];                 // 0xb8
    u32 mValue;                       // 0xc0
};
KSYS_CHECK_SIZE_NX150(EventCounterBase, 0xc8);

}  // namespace ksys::game
