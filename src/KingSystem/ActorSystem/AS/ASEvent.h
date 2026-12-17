#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::as {

/// Information about one event of an animation sequence.
struct ASEvent {
    sead::SafeString mName;  // 0x00
    f32 mValue;              // 0x10: the numeric value the event was authored with
    u32 _14;                 // 0x14
};
KSYS_CHECK_SIZE_NX150(ASEvent, 0x18);

}  // namespace ksys::as
