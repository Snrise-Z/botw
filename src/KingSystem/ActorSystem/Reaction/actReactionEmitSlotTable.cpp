#include "KingSystem/ActorSystem/Reaction/actReactionEmitSlotTable.h"

namespace ksys::reaction {

ReactionEmitSlotTable::ReactionEmitSlotTable() : mCriticalSection() {}

// NON_MATCHING: the two independent stores that clear a slot (the capacity and the
// free-list/buffer pointers) are emitted in the opposite order.
ReactionEmitSlotTable::~ReactionEmitSlotTable() {
    for (s32 i = 0; i < NumSlots; ++i) {
        if (mSlots[i].clear())
            mSlots[i].mCapacity = 0;
    }
}

}  // namespace ksys::reaction
