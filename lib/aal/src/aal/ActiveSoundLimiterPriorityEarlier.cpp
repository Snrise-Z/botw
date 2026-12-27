#include "aal/ActiveSoundLimiterPriorityEarlier.h"

#include "aal/SoundSourceSortFuncs.h"

namespace aal {

ActiveSoundLimiterPriorityEarlier::~ActiveSoundLimiterPriorityEarlier() {}

u32 ActiveSoundLimiterPriorityEarlier::getDebuggerResultWhenLimit_() const {
    return 0x20001;
}

// NON_MATCHING: the shared list helper swaps adjacent nodes instead of relinking once after
// the predecessor scan. The comparisons read only source state, preserving order and ties.
void ActiveSoundLimiterPriorityEarlier::sortSoundSourceList_(
    sead::OffsetList<SoundSource>* list) const {
    if (!list || list->size() < 2)
        return;
    if (mIgnoreStopOrVirtual)
        sortSoundSourceList(list, &SoundSourceSortFuncs::comparePriorityEarlierIgnoreStopOrVirtual);
    else
        sortSoundSourceList(list, &SoundSourceSortFuncs::comparePriorityEarlier);
}

// NON_MATCHING: register allocation differs; the emitted code performs the same bidirectional
// partition and produces the same order.
void ActiveSoundLimiterPriorityEarlier::sortSoundSourceArray_(
    sead::PtrArray<SoundSource>* array) const {
    if (array == nullptr)
        return;
    if (array->size() < 2)
        return;
    if (mIgnoreStopOrVirtual)
        sortSoundSourceArray(array,
                             &SoundSourceSortFuncs::comparePriorityEarlierIgnoreStopOrVirtual);
    else
        sortSoundSourceArray(array, &SoundSourceSortFuncs::comparePriorityEarlier);
}

}  // namespace aal
