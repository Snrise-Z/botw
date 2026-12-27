#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Reasons reported to the sound debugger by the spatial calculator.
enum class DebuggerResult : u32 {
    None = 0,
    CulledByDistance = 0x10000,
    BelowMinimumVolume = 0x10001,
    ZeroPriority = 0x10002,
    Unified = 0x10003,
};

}  // namespace aal
