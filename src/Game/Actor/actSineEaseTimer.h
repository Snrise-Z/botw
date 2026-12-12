#pragma once

#include <basis/seadTypes.h>

namespace uking::act {

/// Eased timer used by the camera animation actions.
class SineEaseTimer {
public:
    SineEaseTimer();
    virtual ~SineEaseTimer() = default;

private:
    f32 mProgress;  // 0x08
    f32 mScale;     // 0x0c
    f64 _10;        // 0x10
    u32 _18;        // 0x18
};

}  // namespace uking::act
