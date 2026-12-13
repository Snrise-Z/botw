#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class Resetter {
    Resetter() = default;
    SEAD_SINGLETON_DISPOSER(Resetter)

public:
    void init();

    bool finishedReset();

private:
    u64 _20 = 0;                      // 0x20
    sead::FixedSafeString<256> _28;   // 0x28
    u8 _140[0x30];                    // 0x140
    u16 _170 = 0;                     // 0x170
    u8 _172 = 0;                      // 0x172
    u32 _174 = 0;                     // 0x174
    sead::FixedSafeString<512> _178;  // 0x178
};
KSYS_CHECK_SIZE_NX150(Resetter, 0x390);

}  // namespace uking
