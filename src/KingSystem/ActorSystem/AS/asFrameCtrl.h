#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::as {

/// Controls how a sequence advances through its frames.
class FrameCtrl {
public:
    FrameCtrl();

private:
    u32 mFlags;           // 0x00
    f32 mFrame;           // 0x04
    f32 mStartFrame;      // 0x08
    f32 mRate;            // 0x0c
    f32 mEndFrame;        // 0x10
    f32 mLoopStartFrame;  // 0x14
    f32 mLoopEndFrame;    // 0x18
    f32 mDuration;        // 0x1c
};
KSYS_CHECK_SIZE_NX150(FrameCtrl, 0x20);

}  // namespace ksys::as
