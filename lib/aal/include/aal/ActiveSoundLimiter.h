#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

class SoundSource;

/// Limits the number of active sound sources of a group or emitter. It caps the number of sound
/// sources that may run at the same time and orders the request list so the sources that should be
/// kept are the ones that survive the cap.
class ActiveSoundLimiter {
public:
    struct Settings {
        s32 mLimit;                   // 0x00
        u8 mStopInsteadOfVirtualize;  // 0x04
        u8 mIgnoreStopOrVirtual;      // 0x05
        u8 _06[2];                    // 0x06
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

    /// Sorts a sound-source offset list with the insertion sort the limiters use. It is shared by
    /// all concrete limiter flavours instead of being copied into every .cpp.
    template <typename Compare>
    static void sortSoundSourceList(sead::OffsetList<SoundSource>* list, Compare compare) {
        SoundSource* source = list->nth(1);

        while (true) {
            SoundSource* prev = list->prev(source);
            SoundSource* next = list->next(source);
            if (compare(prev, source) > 0) {
                bool at_front = false;
                while (true) {
                    SoundSource* p = list->prev(prev);
                    if (p == nullptr) {
                        at_front = true;
                        break;
                    }
                    prev = p;
                    if (compare(prev, source) <= 0)
                        break;
                }

                list->erase(source);
                if (at_front)
                    list->pushFront(source);
                else
                    list->insertAfter(prev, source);
            }

            if (next == nullptr)
                break;
            source = next;
        }
    }

    s32 mLimit;                   // 0x08
    u8 mStopInsteadOfVirtualize;  // 0x0c
    u8 mIgnoreStopOrVirtual;      // 0x0d
    u8 _0e[2];                    // 0x0e
    u32 mVirtualizedBy;           // 0x10
    u8 _14;                       // 0x14
    u8 _15;                       // 0x15
    u8 _16;                       // 0x16
    u8 _17;                       // 0x17
};

KSYS_CHECK_SIZE_NX150(ActiveSoundLimiter, 0x18);

}  // namespace aal
