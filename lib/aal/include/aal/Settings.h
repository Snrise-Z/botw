#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

class OutputDevice;

/// Global audio tuning parameters (frame rate, distance scaling, ...).
// Only the members needed by decompiled code are modelled in full yet.
class Settings : public sead::hostio::Node {
public:
    Settings();
    virtual ~Settings();

    /// Time step of one audio frame in seconds (the wait interval step divided by the base frame
    /// rate); used to advance time based values by one frame.
    f32 getFrameDelta() const { return mFrameWaitIntervalStepRate; }

    s32 mOutputMode;                 // 0x08
    u32 _0c;                         // 0x0c
    OutputDevice* mOutputDevice;     // 0x10
    f32 mVolumeScale;                // 0x18
    f32 mBaseFPS;                    // 0x1c
    f32 mFrameWaitIntervalStep;      // 0x20
    f32 mFrameWaitIntervalStepRate;  // 0x24
    f32 mLengthPerMeter;             // 0x28
    f32 mLengthPerMeterSquared;      // 0x2c
    f32 _30;                         // 0x30
    f32 _34;                         // 0x34
    f32 _38;                         // 0x38
    f32 _3c;                         // 0x3c
    f32 _40;                         // 0x40
    f32 _44;                         // 0x44
    f32 _48;                         // 0x48
    f32 _4c;                         // 0x4c
    u16 _50;                         // 0x50
    u8 _52[2];                       // 0x52
    u32 _54;                         // 0x54
    u32 _58;                         // 0x58
    u32 _5c;                         // 0x5c
};

KSYS_CHECK_SIZE_NX150(Settings, 0x60);

}  // namespace aal
