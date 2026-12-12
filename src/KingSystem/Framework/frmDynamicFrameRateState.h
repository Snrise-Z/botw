#pragma once

#include <basis/seadTypes.h>
#include <nn/os.h>

namespace ksys::frm {

/// Holds the current state of the dynamic frame rate controller.
class DynamicFrameRateState {
public:
    DynamicFrameRateState();
    virtual ~DynamicFrameRateState();

    u32 mDisplayRate;        // 0x08
    u32 mMaximumRate;        // 0x0c
    u32 mCurrentRate;        // 0x10
    u32 mPreviousRate;       // 0x14
    u32 mTargetRate;         // 0x18
    nn::os::Tick mLastTick;  // 0x20
    u64 mMetricA;            // 0x28
    u64 mMetricB;            // 0x30
    f32 mThreshold;          // 0x38
    bool mEnabled;           // 0x3c
    u8 mState[4];            // 0x3d
};

}  // namespace ksys::frm
