#include "Game/UI/uiControlGuidePart.h"

#include <heap/seadHeap.h>

namespace uking::ui {

ControlGuidePart::ControlGuidePart() = default;

ControlGuidePart::~ControlGuidePart() {
    mControls.freeBuffer();
    mEntries.freeBuffer();
}

void ControlGuidePart::init(sead::Heap* heap, s32 num_controls) {
    if (!heap || num_controls <= 0)
        return;

    // The two allocations are independent; the count is the size of the control group.
    mNumGuides = num_controls;
    mControls.tryAllocBuffer(mNumGuides, heap);
    mEntries.tryAllocBuffer(mNumGuides, heap);
}

}  // namespace uking::ui
