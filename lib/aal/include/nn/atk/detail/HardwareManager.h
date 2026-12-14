#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/BiquadFilterCallback.h>

namespace nn {
namespace atk {

/// Output channel configuration requested from the sound system.
enum OutputMode {
    OutputMode_Mono = 0,
    OutputMode_Stereo = 1,
    OutputMode_Surround = 2,
};

/// Physical output the sound system renders to.
enum OutputDevice {
    OutputDevice_TV = 0,
    OutputDevice_Controller = 1,
};

namespace detail {
namespace driver {

/// Owns the audio hardware renderer and the biquad filter callbacks registered with it.
class HardwareManager {
public:
    /// Registers or clears the callback used to compute the coefficients of the filter with the
    /// given hardware register index.
    void SetBiquadFilterCallback(s32 index, const nn::atk::BiquadFilterCallback* callback);

    /// Changes the output mode and device of the hardware renderer.
    void SetOutputMode(nn::atk::OutputMode mode, nn::atk::OutputDevice device);

    /// Sample rate (in Hz) the audio renderer is currently configured for.
    s32 getSampleRate() const { return mSampleRate; }

private:
    u8 _00[0x648];    // 0x00
    s32 mSampleRate;  // 0x648
};

}  // namespace driver
}  // namespace detail
}  // namespace atk
}  // namespace nn
