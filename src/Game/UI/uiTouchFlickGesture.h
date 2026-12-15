#pragma once

#include <basis/seadTypes.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <nn/os.h>

#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Tracks a flick (a quick swipe) on the touch screen.
class TouchFlickGesture {
public:
    TouchFlickGesture();
    virtual ~TouchFlickGesture();

    sead::BoundBox2f& getArea();

    /// Returns the number of recent frames the flick direction is computed from.
    u8 getHistoryFrames() const;

private:
    // Bit 0 is set while the flick is being tracked, bit 1 is set while the gesture is enabled.
    u8 mFlags;                  // 0x08
    u8 mHistoryFrames;          // 0x09
    u32 mState;                 // 0x0c
    f32 mMinDistance;           // 0x10
    f32 mMaxDistance;           // 0x14
    f32 mDistance;              // 0x18
    u64 mMaxDuration;           // 0x20
    sead::Vector2f mStartPos;   // 0x28
    sead::Vector2f mDirection;  // 0x30
    nn::os::Tick mTimestamp;    // 0x38
    sead::BoundBox2f mArea;     // 0x40
};
KSYS_CHECK_SIZE_NX150(TouchFlickGesture, 0x50);

}  // namespace uking::ui
