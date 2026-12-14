#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <prim/seadEnum.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

/// The concrete active-sound limiter implementations selectable by group resources.
SEAD_ENUM(ActiveSoundLimiterType, Invalid, PriorityEarlier, PriorityLater, Earlier, Later)

class SoundSource;

/// Limits the number of active sound sources of a group or emitter. It caps the number of sound
/// sources that may run at the same time and orders the request list so the sources that should be
/// kept are the ones that survive the cap.
class ActiveSoundLimiter {
public:
    friend class GroupLimiter;

    struct Settings {
        s32 mLimit;                     // 0x00
        bool mStopInsteadOfVirtualize;  // 0x04
        bool mIgnoreStopOrVirtual;      // 0x05
        u8 _06[2];                      // 0x06
    };

    ActiveSoundLimiter();
    void setup(const Settings& settings);
    void calcLimit(sead::OffsetList<SoundSource>* list);

    virtual ~ActiveSoundLimiter() {}

    /// Bit mask reported to the debugger when the limit is exceeded.
    virtual u32 getDebuggerResultWhenLimit_() const = 0;
    virtual void sortSoundSourceList_(sead::OffsetList<SoundSource>* list) const = 0;
    virtual void sortSoundSourceArray_(sead::PtrArray<SoundSource>* array) const = 0;

protected:
    /// Sorts a sound-source pointer array with the bidirectional partition the limiters use. It is
    /// shared by all concrete limiter flavours instead of being copied into every .cpp.
    template <typename Compare>
    static void sortSoundSourceArray(sead::PtrArray<SoundSource>* array, Compare compare) {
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

    /// Sorts a sound-source offset list into the order the limiter keeps. The concrete limiter
    /// flavours only differ in the comparison predicate, so the insertion sort is shared instead
    /// of being copied into every .cpp. A source that outranks its predecessors is bubbled left
    /// one neighbour at a time.
    template <typename Compare>
    static void sortSoundSourceList(sead::OffsetList<SoundSource>* list, Compare compare) {
        SoundSource* source = list->nth(1);
        while (source != nullptr) {
            SoundSource* next = list->next(source);
            SoundSource* prev = list->prev(source);
            while (prev != nullptr && compare(prev, source) > 0) {
                list->swap(prev, source);
                prev = list->prev(source);
            }
            source = next;
        }
    }

    s32 mLimit;                     // 0x08
    bool mStopInsteadOfVirtualize;  // 0x0c
    bool mIgnoreStopOrVirtual;      // 0x0d
    u8 _0e[2];                      // 0x0e
    u32 mVirtualizedBy;             // 0x10
    bool mIgnoreUnified;            // 0x14
    u8 _15;                         // 0x15
    bool mCheckVirtualized;         // 0x16
    u8 _17;                         // 0x17
};

KSYS_CHECK_SIZE_NX150(ActiveSoundLimiter, 0x18);

}  // namespace aal
