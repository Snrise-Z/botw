#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/BiquadFilterCallback.h>
#include <nn/audio.h>
#include <nn/os.h>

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

    /// Starts fading the master volume to the given value over the given number of frames.
    void SetMasterVolume(f32 volume, s32 fade_frames);

    /// Master volume the renderer currently uses, interpolated while a fade is in progress.
    f32 GetMasterVolume() const {
        const s32 fade_frame = mMasterVolumeFadeFrame;
        const s32 fade_frames = mMasterVolumeFadeFrames;
        f32 volume = mMasterVolumeFadeEnd;
        if (fade_frame < fade_frames)
            volume = mMasterVolumeFadeStart + (static_cast<f32>(fade_frame) *
                                               (mMasterVolumeFadeEnd - mMasterVolumeFadeStart)) /
                                                  static_cast<f32>(fade_frames);
        return volume;
    }

    /// Sample rate (in Hz) the audio renderer is currently configured for.
    s32 getSampleRate() const { return mAudioRendererParameter.sampleRate; }

    /// Whether the audio renderer has been set up.
    bool isInitialized() const { return mInitialized; }

    /// Configuration of the audio renderer owned by this manager.
    nn::audio::AudioRendererConfig& getAudioRendererConfig() { return mAudioRendererConfig; }

    /// Mutex guarding access to the audio renderer.
    nn::os::MutexType& getAudioRendererMutex() { return mAudioRendererMutex; }

    /// Circular buffer sink the audio renderer writes its output to.
    nn::audio::CircularBufferSinkType& getCircularBufferSink() { return mCircularBufferSink; }

private:
    bool mInitialized = false;  // 0x00
    u8 _01[0x17];               // 0x01

    nn::audio::AudioRendererConfig mAudioRendererConfig;        // 0x18
    u8 _70[0x6c];                                               // 0x70
    f32 mMasterVolumeFadeStart;                                 // 0xdc
    f32 mMasterVolumeFadeEnd;                                   // 0xe0
    s32 mMasterVolumeFadeFrames;                                // 0xe4
    s32 mMasterVolumeFadeFrame;                                 // 0xe8
    u8 _ec[0x55c];                                              // 0xec
    nn::audio::AudioRendererParameter mAudioRendererParameter;  // 0x648
    u8 _684[0xdc];                                              // 0x684
    nn::os::MutexType mAudioRendererMutex;                      // 0x760
    u8 _780[0xb0];                                              // 0x780
    nn::audio::CircularBufferSinkType mCircularBufferSink;      // 0x830
    nn::audio::MemoryPoolType mCircularBufferSinkMemoryPool;    // 0x838
    u64 mCircularBufferSinkBufferSize;                          // 0x840
};

}  // namespace driver
}  // namespace detail
}  // namespace atk
}  // namespace nn
