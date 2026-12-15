#pragma once

#include <basis/seadTypes.h>
#include <math/seadBoundBox.h>
#include <nn/os.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Tracks a tap (press and release without much movement) on the touch screen.
class TouchTapGesture {
public:
    TouchTapGesture();
    virtual ~TouchTapGesture();

    sead::BoundBox2f& getArea();

private:
    // Bit 0 is set while the tap is being tracked, bit 1 is set while the gesture is enabled.
    u8 mFlags;                // 0x08
    u8 mCount;                // 0x09
    u8 mMaxCount;             // 0x0a
    u32 mState;               // 0x0c
    f32 mMaxDistanceSquared;  // 0x10
    u64 mMaxDuration;         // 0x18
    nn::os::Tick mTimestamp;  // 0x20
    sead::BoundBox2f mArea;   // 0x28
};
KSYS_CHECK_SIZE_NX150(TouchTapGesture, 0x38);

}  // namespace uking::ui
