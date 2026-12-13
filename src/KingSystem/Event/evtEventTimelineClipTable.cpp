#include "KingSystem/Event/evtEventTimelineClipTable.h"

namespace ksys::evt {

// NON_MATCHING: the compiler initializes the slots and clips in a different store order and
// unrolls the clip loop by two entries instead of four; the initialized values are identical.
EventTimelineClipTable::EventTimelineClipTable() {
    for (s32 i = 0; i < 16; ++i)
        mSlots[i].mIndex = i;

    for (s32 i = 0; i < 1024; ++i)
        mClips[i] = Clip{0, 0, -1};
}

}  // namespace ksys::evt
