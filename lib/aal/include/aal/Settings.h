#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

#include "aal/DeviceType.h"
#include "aal/InteriorType.h"
#include "aal/OutputMode.h"
#include "aal/SpeakerBalanceMode.h"
#include "aal/VirtualSpeakerPlacement.h"

namespace sead {
class Heap;
}

namespace aal {

class OutputDevice;

/// Global audio tuning parameters (frame rate, distance scaling, ...).
class Settings : public sead::hostio::Node {
public:
    Settings();
    ~Settings();

    void initialize(VirtualSpeakerPlacement placement,
                    const sead::Buffer<InteriorType>* stereo_interiors,
                    const sead::Buffer<InteriorType>* surround_interiors, f32 scale,
                    sead::Heap* heap);
    void calc();
    void setOutputMode(OutputMode mode, DeviceType device);
    void setBaseFPS(f32 fps);
    void setFrameWaitIntervalStepRate(f32 rate);
    void setLengthPerMeter(f32 length);
    f32 getDopplerPitchMin() const;
    f32 getDopplerPitchMax() const;
    void setSpeakerBalanceMode(OutputMode mode, SpeakerBalanceMode balance_mode);
    SpeakerBalanceMode getCurrentSpeakerBalanceMode(DeviceType device) const;

    /// Time step of one audio frame in seconds (the wait interval step divided by the base frame
    /// rate); used to advance time based values by one frame.
    f32 getFrameDelta() const { return mFrameWaitIntervalStepRate; }

    OutputMode mOutputMode;                     // 0x08
    u32 _0c;                                    // 0x0c
    OutputDevice* mOutputDevice;                // 0x10
    f32 mVolumeScale;                           // 0x18
    f32 mBaseFPS;                               // 0x1c
    f32 mFrameWaitIntervalStep;                 // 0x20
    f32 mFrameWaitIntervalStepRate;             // 0x24
    f32 mLengthPerMeter;                        // 0x28
    f32 mLengthPerMeterSquared;                 // 0x2c
    f32 mSoundSpeed;                            // 0x30
    f32 mSoundSpeedPerFrame;                    // 0x34
    f32 mDopplerPitchMin;                       // 0x38
    f32 mDopplerPitchMax;                       // 0x3c
    s32 mDopplerMode;                           // 0x40
    f32 mTVOutputVolume;                        // 0x44
    f32 mBuiltInSpeakerOutputVolume;            // 0x48
    f32 mStereoJackOutputVolume;                // 0x4c
    u16 mEnableFlags;                           // 0x50 (bit 0: stream assets accepted)
    u8 _52[2];                                  // 0x52
    SpeakerBalanceMode mSpeakerBalanceMode[3];  // 0x54

private:
    /// Maps an output mode to a valid index into mSpeakerBalanceMode.
    s32 getSpeakerBalanceModeIndex(OutputMode mode) const {
        const s32 index = static_cast<s32>(mode);
        return static_cast<u32>(index) < 3u ? index : 0;
    }
};

KSYS_CHECK_SIZE_NX150(Settings, 0x60);

}  // namespace aal
