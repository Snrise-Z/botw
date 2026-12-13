#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Timer that drives a sine-shaped 0..1 progress curve, used by the camera event
/// animation actions to interpolate camera parameters.
class SineEaseTimer {
public:
    SineEaseTimer();
    virtual ~SineEaseTimer() = default;

    // 0x08
    f32 mDuration{};
    // 0x0c
    f32 mScale{1.0f};
    // 0x10
    f32 mRate{};
    // 0x14
    f32 mProgress{};
    // 0x18
    f32 mValue{};
};

KSYS_CHECK_SIZE_NX150(SineEaseTimer, 0x20);

}  // namespace uking::act
