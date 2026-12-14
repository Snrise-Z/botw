#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

class SoundSource;

/// Caps the number of sound sources that may run at the same time and orders the request list so
/// the sources that should be kept are the ones that survive the cap.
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
