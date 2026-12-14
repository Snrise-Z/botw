#pragma once

#include <basis/seadTypes.h>

#include "aal/DeviceType.h"

namespace sead {
class Heap;
}

namespace aal {

class OutputMode;

/// Owns the nn::atk sound system that the audio library runs on.
class SDKFoundation {
public:
    /// Parameters used to initialise the sound system.
    // Only the layout and the default values are modelled so far; the field names are
    // inferred from SDKFoundation::initialize.
    struct InitializeArg {
        u32 mNumChannels;          // 0x00
        u32 _04;                   // 0x04
        u64 mSoundHeapSize;        // 0x08
        u64 mStreamHeapSize;       // 0x10
        s32 mHeapMode;             // 0x18
        s32 _1c;                   // 0x1c
        u64 mConeHeapSize;         // 0x20
        f32 mMemorySizeRate;       // 0x28
        s32 _2c;                   // 0x2c
        u64 mHeapSize;             // 0x30
        s32 mNumSoundSource;       // 0x38
        s32 _3c;                   // 0x3c
        u64 _40;                   // 0x40
        u64 _48;                   // 0x48
        u64 _50;                   // 0x50
        s32 mSoundPlayerCount;     // 0x58
        s32 mSampleRate;           // 0x5c
        s32 mWorkerCount;          // 0x60
        s32 mStreamReadCacheSize;  // 0x64

        InitializeArg();
    };

    SDKFoundation();
    ~SDKFoundation();

    void initialize(const InitializeArg& arg, sead::Heap* heap);
    void finalize();
    void calc();

    void setOutputMode(OutputMode mode, DeviceType device);
    void setTVOutputVolume(f32 volume);
    void setBuildInSpeakerOutputVolume(f32 volume);
    void setStereoJackOutputVolume(f32 volume);
};

static_assert(sizeof(SDKFoundation::InitializeArg) == 0x68,
              "aal::SDKFoundation::InitializeArg size mismatch");

}  // namespace aal
