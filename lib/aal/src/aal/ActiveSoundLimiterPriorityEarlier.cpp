#include "aal/ActiveSoundLimiterPriorityEarlier.h"

#include "aal/SoundSource.h"
#include "aal/SoundSourceSortFuncs.h"

namespace aal {

namespace {

template <typename Compare>
void sortSoundSourceList(sead::OffsetList<SoundSource>* list, Compare compare) {
    auto it = list->robustBegin(list->nth(1));
    auto end = list->robustEnd();
    while (it != end) {
        SoundSource& source = *it;
        SoundSource* prev = list->prev(&source);
        if (prev != nullptr && compare(prev, &source) > 0) {
            SoundSource* insert_before = prev;
            SoundSource* p = list->prev(prev);
            while (p != nullptr && compare(p, &source) > 0) {
                insert_before = p;
                p = list->prev(p);
            }
            list->erase(&source);
            list->insertBefore(insert_before, &source);
        }
        ++it;
    }
}

template <typename Compare>
void sortSoundSourceArray(sead::PtrArray<SoundSource>* array, Compare compare) {
    SoundSource** sources = array->data();
    s32 a = 0;
    s32 b = array->size() - 1;
    while (true) {
        s32 c = b;
        b = a;
        s32 i = a;

        s32 k = 0;
        while (i + k < c) {
            if (compare(sources[i + k], sources[i + k + 1]) > 0) {
                ++k;
                SoundSource* tmp = sources[i + k];
                sources[i + k] = sources[i + k - 1];
                sources[i + k - 1] = tmp;
                i += k;
                b = i - 1;
                k = 0;
                continue;
            }
            ++k;
        }
        if (a == b)
            return;

        c = a;
        a = b;
        i = b;
        k = 0;
        while (i + k > c) {
            if (compare(sources[i + k], sources[i + k - 1]) < 0) {
                --k;
                SoundSource* tmp = sources[i + k];
                sources[i + k] = sources[i + k + 1];
                sources[i + k + 1] = tmp;
                i += k;
                a = i + 1;
                k = 0;
                continue;
            }
            --k;
        }
        if (a == b)
            return;
    }
}

}  // namespace

ActiveSoundLimiterPriorityEarlier::~ActiveSoundLimiterPriorityEarlier() {}

u32 ActiveSoundLimiterPriorityEarlier::getDebuggerResultWhenLimit_() const {
    return 0x20001;
}

// NON_MATCHING: the original relinks the list nodes directly, while the OffsetList API used here
// also maintains the element count and null-checks the neighbours; the resulting order is
// identical.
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

// NON_MATCHING: the compiler chooses a different induction-variable form and schedules the two
// partition loops differently; the resulting order is identical.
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
