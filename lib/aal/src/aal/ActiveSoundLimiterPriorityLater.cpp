#include "aal/ActiveSoundLimiterPriorityLater.h"

#include "aal/SoundSourceSortFuncs.h"

namespace aal {

ActiveSoundLimiterPriorityLater::~ActiveSoundLimiterPriorityLater() {}

u32 ActiveSoundLimiterPriorityLater::getDebuggerResultWhenLimit_() const {
    return 0x20001;
}

// NON_MATCHING: the shared list helper swaps adjacent nodes instead of relinking once after
// the predecessor scan. The comparisons read only source state, preserving order and ties.
void ActiveSoundLimiterPriorityLater::sortSoundSourceList_(
    sead::OffsetList<SoundSource>* list) const {
    if (!list || list->size() < 2)
        return;
    if (mIgnoreStopOrVirtual)
        sortSoundSourceList(list, &SoundSourceSortFuncs::comparePriorityLaterIgnoreStopOrVirtual);
    else
        sortSoundSourceList(list, &SoundSourceSortFuncs::comparePriorityLater);
}

// NON_MATCHING: register allocation differs; the emitted code performs the same bidirectional
// partition and produces the same order.
void ActiveSoundLimiterPriorityLater::sortSoundSourceArray_(
    sead::PtrArray<SoundSource>* array) const {
    if (array == nullptr)
        return;
    if (array->size() < 2)
        return;
    if (mIgnoreStopOrVirtual)
        sortSoundSourceArray(array, &SoundSourceSortFuncs::comparePriorityLaterIgnoreStopOrVirtual);
    else
        sortSoundSourceArray(array, &SoundSourceSortFuncs::comparePriorityLater);
}

}  // namespace aal
