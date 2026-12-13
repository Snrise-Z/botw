#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::evt {

/// Table that maps timeline clips to the slots that are currently playing them.
class EventTimelineClipTable {
public:
    EventTimelineClipTable();

private:
    /// A slot that a timeline can use to play clips.
    struct Slot {
        u32 mValue = 0;       // 0x00
        u32 mIndex = 0;       // 0x04
        bool mInUse = false;  // 0x08
    };

    /// A clip that is associated with a slot.
    struct Clip {
        u32 _00;         // 0x00
        u32 _04;         // 0x04
        s32 mSlotIndex;  // 0x08
    };

    Slot mSlots[16];    // 0x000
    Clip mClips[1024];  // 0x0c0
};
KSYS_CHECK_SIZE_NX150(EventTimelineClipTable, 0x30c0);

}  // namespace ksys::evt
