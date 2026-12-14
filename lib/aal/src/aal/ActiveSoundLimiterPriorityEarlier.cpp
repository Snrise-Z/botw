#include "aal/ActiveSoundLimiterPriorityEarlier.h"

#include "aal/SoundSourceSortFuncs.h"

namespace aal {

ActiveSoundLimiterPriorityEarlier::~ActiveSoundLimiterPriorityEarlier() {}

u32 ActiveSoundLimiterPriorityEarlier::getDebuggerResultWhenLimit_() const {
    return 0x20001;
}

// NON_MATCHING: the inlined insertion sort relinks the nodes through the public list API, which
// also keeps the element count in sync around every relink, whereas the original relinks the nodes
// directly. The sorted order and the resulting list are identical.
void ActiveSoundLimiterPriorityEarlier::sortSoundSourceList_(
    sead::OffsetList<SoundSource>* list) const {
    if (list == nullptr)
        return;
    if (list->size() < 2)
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
