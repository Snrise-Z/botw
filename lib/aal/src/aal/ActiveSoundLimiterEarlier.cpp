#include "aal/ActiveSoundLimiterEarlier.h"

#include "aal/SoundSourceSortFuncs.h"

namespace aal {

ActiveSoundLimiterEarlier::~ActiveSoundLimiterEarlier() {}

u32 ActiveSoundLimiterEarlier::getDebuggerResultWhenLimit_() const {
    return 0x20002;
}

// NON_MATCHING: the original relinks the list nodes directly with sead's erase/insert helpers,
// while this bubbles the source left one neighbour at a time with sead::ListImpl::swap. The
// emitted instruction sequence differs but the resulting order is identical.
void ActiveSoundLimiterEarlier::sortSoundSourceList_(sead::OffsetList<SoundSource>* list) const {
    if (list == nullptr)
        return;
    if (list->size() < 2)
        return;

    if (mIgnoreStopOrVirtual)
        sortSoundSourceList(list, &SoundSourceSortFuncs::compareEarlierPriorityIgnoreStopOrVirtual);
    else
        sortSoundSourceList(list, &SoundSourceSortFuncs::compareEarlierPriority);
}

// NON_MATCHING: register allocation and instruction scheduling differ; the emitted function also
// hoists the size() < 2 early return ahead of the mIgnoreStopOrVirtual dispatch, while the
// original places it inside each branch. The same bidirectional partition and order are produced.
void ActiveSoundLimiterEarlier::sortSoundSourceArray_(sead::PtrArray<SoundSource>* array) const {
    if (array == nullptr)
        return;
    if (array->size() < 2)
        return;

    if (mIgnoreStopOrVirtual) {
        sortSoundSourceArray(array,
                             &SoundSourceSortFuncs::compareEarlierPriorityIgnoreStopOrVirtual);
    } else {
        sortSoundSourceArray(array, &SoundSourceSortFuncs::compareEarlierPriority);
    }
}

}  // namespace aal
