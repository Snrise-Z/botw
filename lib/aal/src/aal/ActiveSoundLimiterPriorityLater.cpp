#include "aal/ActiveSoundLimiterPriorityLater.h"

#include "aal/SoundSourceSortFuncs.h"

namespace aal {

ActiveSoundLimiterPriorityLater::~ActiveSoundLimiterPriorityLater() {}

u32 ActiveSoundLimiterPriorityLater::getDebuggerResultWhenLimit_() const {
    return 0x20001;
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
