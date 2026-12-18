#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// Result of a safe-position nav mesh query. The constructor (0x7100f7e9f0) has not been
/// decompiled yet; only its size is known.
class SafePosQueryResult {
public:
    SafePosQueryResult();

    void* _0{};   // 0x0
    s32 mId;      // 0x8
    void* _10{};  // 0x10
};
KSYS_CHECK_SIZE_NX150(SafePosQueryResult, 0x18);

}  // namespace ksys::phys
