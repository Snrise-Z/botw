#pragma once

#include <basis/seadTypes.h>
#include <nn/atk/BiquadFilterCallback.h>
#include <nn/audio.h>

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
    /// Rendering parameters derived from the sound system configuration.
    struct HardwareManagerParameter {
        s32 mSampleRate;                     // 0x00
        s32 mSampleCount;                    // 0x04
        bool mUsePerformanceFrameBuffer;     // 0x08
        u8 _09[3];                           // 0x09
        s32 mWorkerCount;                    // 0x0c
        bool mEnableMixBuffer;               // 0x10
        bool mEnableAdditionalMixBuffer;     // 0x11
        bool mUseManyMixBuffers;             // 0x12
        bool mUseRecorder;                   // 0x13
        u32 mWorkBufferParameter;            // 0x14
        bool mUseCircularBufferSink;         // 0x18
        bool mUseDefaultMixBuffers;          // 0x19
        bool mIsSurround;                    // 0x1a
        bool mUseSoundThread;                // 0x1b
        bool mIsVoiceDropEnabled;            // 0x1c
        bool mEnableAuxBusEffect;            // 0x1d
        bool mEnableAdditionalAuxBusEffect;  // 0x1e
        bool mEnableFinalMixEffect;          // 0x1f
    };
    static_assert(sizeof(HardwareManagerParameter) == 0x20,
                  "nn::atk::detail::driver::HardwareManager::HardwareManagerParameter "
                  "size mismatch");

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

    /// Output mode the audio renderer currently uses for the given device.
    nn::atk::OutputMode getOutputMode(nn::atk::OutputDevice device) const {
        return mOutputMode[device];
    }

    /// Sample rate (in Hz) the audio renderer is currently configured for.
    s32 getSampleRate() const { return mSampleRate; }

    /// Whether the audio renderer has been set up.
    bool isInitialized() const { return mInitialized; }

    /// Configuration of the audio renderer owned by this manager.
    nn::audio::AudioRendererConfig& getAudioRendererConfig() { return mAudioRendererConfig; }

    void AttachMemoryPool(nn::audio::MemoryPoolType* pool, void* buffer, u64 size, bool attach);
    void DetachMemoryPool(nn::audio::MemoryPoolType* pool, bool detach);
    void Finalize();

    u64 GetRequiredMemSize(const HardwareManagerParameter& param) const;
    u64 GetRequiredPerformanceFramesBufferSize(const HardwareManagerParameter& param) const;
    u64 GetRequiredRecorderWorkBufferSize(const HardwareManagerParameter& param) const;
    u64 GetRequiredCircularBufferSinkWithMemoryPoolBufferSize(
        const HardwareManagerParameter& param) const;
    u64 GetRequiredMemSizeForMemoryPool(s32 voiceCount) const;

private:
    bool mInitialized = false;  // 0x00
    u8 _01[0x17];               // 0x01

    nn::audio::AudioRendererConfig mAudioRendererConfig;  // 0x18
    u8 _70[0x60];                                         // 0x70
    nn::atk::OutputMode mOutputMode[2];                   // 0xd0
    u8 _d8[4];                                            // 0xd8
    f32 mMasterVolumeFadeStart;                           // 0xdc
    f32 mMasterVolumeFadeEnd;                             // 0xe0
    s32 mMasterVolumeFadeFrames;                          // 0xe4
    s32 mMasterVolumeFadeFrame;                           // 0xe8
    u8 _ec[0x55c];                                        // 0xec
    s32 mSampleRate;                                      // 0x648
};

}  // namespace driver
}  // namespace detail
}  // namespace atk
}  // namespace nn
