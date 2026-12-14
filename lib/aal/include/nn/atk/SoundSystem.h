/**
 * @file SoundSystem.h
 * @brief Sound system.
 */

#pragma once

#include <basis/seadTypes.h>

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

class SoundSystem {
public:
    /// Parameters used to configure the sound system.
    struct SoundSystemParam {
        SoundSystemParam();

        s32 mNumChannels;          // 0x00
        s32 _04;                   // 0x04
        u64 mSoundHeapSize;        // 0x08
        u64 mStreamReadCacheSize;  // 0x10
        u32 _18;                   // 0x18
        u32 _1c;                   // 0x1c
        s32 mHeapMode;             // 0x20
        u32 _24;                   // 0x24
        u64 mConeHeapSize;         // 0x28
        u32 _30;                   // 0x30
        u32 _34;                   // 0x34
        u32 _38;                   // 0x38
        u32 _3c;                   // 0x3c
        s32 mSampleRate;           // 0x40
        s32 _44;                   // 0x44
        s32 mWorkerCount;          // 0x48
        s32 _4c;                   // 0x4c
        u16 _50;                   // 0x50
        u16 _52;                   // 0x52
        u32 _54;                   // 0x54
        s32 mSoundPlayerCount;     // 0x58
        s32 mSoundPlayerCountMax;  // 0x5c
        u32 _60;                   // 0x60
        u16 _64;                   // 0x64
        u16 _66;                   // 0x66
        u8 _68;                    // 0x68
        bool mEnable;              // 0x69
        u8 _6a[2];                 // 0x6a
        u32 _6c;                   // 0x6c
    };

    static s32 GetRendererChannelCountMax();
    static s32 GetRendererSampleCount();

    /// Size of the circular buffer that the audio renderer writes its output to.
    static u64 GetCircularBufferSinkBufferSize();

    static u64 GetRequiredMemSize(const SoundSystemParam& param);
    static void Initialize(const SoundSystemParam& param, u64 buffer, u64 size);
    static bool IsInitialized();
    static void Finalize();
};

static_assert(sizeof(SoundSystem::SoundSystemParam) == 0x70,
              "nn::atk::SoundSystem::SoundSystemParam size mismatch");

}  // namespace atk
}  // namespace nn
