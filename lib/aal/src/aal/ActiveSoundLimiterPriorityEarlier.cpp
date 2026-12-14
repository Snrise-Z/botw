#include "aal/ActiveSoundLimiterPriorityEarlier.h"

#include "aal/SoundSource.h"
#include "aal/SoundSourceSortFuncs.h"

namespace aal {

namespace {

template <typename Compare>
void sortSoundSourceArray(sead::PtrArray<SoundSource>* array, Compare compare) {
    SoundSource** sources = array->data();
    s32 a = 0;
    s32 b = array->size() - 1;
    while (true) {
        s32 c = b;
        b = a;
        s32 i = a;

        SoundSource** p = sources + i;
        s32 k = 0;
        while (true) {
            if (i + k >= c) {
                if (a == b)
                    return;
                c = a;
                a = b;
                i = b;
                break;
            }
            s32 cmp = compare(p[k], p[k + 1]);
            ++k;
            if (cmp > 0) {
                SoundSource* tmp = p[k];
                p[k] = p[k - 1];
                p[k - 1] = tmp;
                i += k;
                b = i - 1;
                k = 0;
                p = sources + i;
            }
        }

        p = sources + i;
        k = 0;
        while (true) {
            if (i + k <= c) {
                if (a == b)
                    return;
                break;
            }
            s32 cmp = compare(p[k], p[k - 1]);
            --k;
            if (cmp < 0) {
                SoundSource* tmp = p[k];
                p[k] = p[k + 1];
                p[k + 1] = tmp;
                i += k;
                a = i + 1;
                k = 0;
                p = sources + i;
            }
        }
    }
}

}  // namespace

ActiveSoundLimiterPriorityEarlier::~ActiveSoundLimiterPriorityEarlier() {}

u32 ActiveSoundLimiterPriorityEarlier::getDebuggerResultWhenLimit_() const {
    return 0x20001;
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
