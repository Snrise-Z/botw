#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// One pad-repeat configuration: which buttons repeat and the timing of the repeat.
struct PadRepeatSetting {
    u32 mButtonMask;    // 0x00
    u32 mHoldFrames;    // 0x04
    u32 mRepeatFrames;  // 0x08
    u8 mDelayFrames;    // 0x0c
    u8 mPulseFrames;    // 0x0d
    u8 mReleaseFrames;  // 0x0e
    u8 mFlags;          // 0x0f
};
KSYS_CHECK_SIZE_NX150(PadRepeatSetting, 0x10);

}  // namespace uking::ui
