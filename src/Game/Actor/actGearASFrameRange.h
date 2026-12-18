#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Frame range of one animal move gear animation in which the gear may be switched.
struct GearASFrameRange {
    /// First frame of the range.
    f32 mStart;  // 0x00
    /// Last frame of the range.
    f32 mEnd;  // 0x04
};
KSYS_CHECK_SIZE_NX150(GearASFrameRange, 0x8);

}  // namespace uking::act
