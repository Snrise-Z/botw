#pragma once

#include <basis/seadTypes.h>

// The SoundStartable declaration is owned by the nnware library. It is included through a path
// relative to this file so that aal headers do not depend on the target's include directories
// (xlink2 includes them but does not link aal).
#include "../../../../nnware/lib/atk/include/nn/atk/atk_SoundStartable.h"

namespace nn::atk {

class StreamRegionCallbackParam;
enum class StreamRegionCallbackResult : s32;

/// Callback invoked when a stream sound crosses a region boundary.
using StreamRegionCallback = StreamRegionCallbackResult (*)(StreamRegionCallbackParam*, void*);

}  // namespace nn::atk

namespace nn::atk {

/// Parameters of a sound start request.
///
/// The layout is defined by the sound archive player; the aliased members keep the offsets of the
/// original record, which is why some of them are still unnamed.
struct SoundStartable::StartInfo {
    /// Start parameters of one stream track.
    struct StreamTrack {
        u8 volume = 0;                  // 0x00
        u8 _01 = 0;                     // 0x01
        u8 _02 = 0;                     // 0x02
        u8 _03;                         // 0x03
        u8 priority = 0x7f;             // 0x04
        u8 _05 = 0;                     // 0x05
        u8 _06 = 0;                     // 0x06
        u8 _07 = 0;                     // 0x07
        u8 flags = 0x40;                // 0x08
        u8 _09 = 0;                     // 0x09
        u8 _0a = 0;                     // 0x0a
        u8 channelCount = 0;            // 0x0b
        u8 channels[2] = {0xff, 0xff};  // 0x0c
    };

    /// Stream-specific start parameters.
    struct StreamTrackInfo {
        u16 trackMask = 0;      // 0x00
        u16 channelCount = 0;   // 0x02
        f32 volume = 1.0f;      // 0x04
        u8 priority = 0x7f;     // 0x08
        u8 _09 = 0;             // 0x09
        u8 _0a = 0;             // 0x0a
        u8 _0b = 0;             // 0x0b
        StreamTrack tracks[8];  // 0x0c
        u32 streamFlags = 0;    // 0x7c
    };

    /// Stream file and callback start parameters.
    struct StreamSoundInfo {
        const char* filePath = nullptr;           // 0x00
        u64 _08 = 0;                              // 0x08
        u64 _10 = 0;                              // 0x10
        StreamRegionCallback callback = nullptr;  // 0x18
        void* callbackParam = nullptr;            // 0x20
        const void* streamData = nullptr;         // 0x28
        u8 _30 = 0;                               // 0x30
        u64 _38 = 0;                              // 0x38
    };

    /// Sequence sound start parameters. Not filled in by aal yet.
    struct SequenceSoundInfo {
        u64 _00 = 0;                      // 0x00
        u64 _08 = 0;                      // 0x08
        u64 _10 = 0xffffffffffffffffull;  // 0x10
        u64 _18 = 0xffffffffffffffffull;  // 0x18
    };

    u32 enableFlags = 0;                  // 0x00
    u32 sampleOffsetCount;                // 0x04
    u32 sampleOffset;                     // 0x08
    u32 _0c;                              // 0x0c
    u32 _10;                              // 0x10
    u32 _14;                              // 0x14
    SequenceSoundInfo sequenceSoundInfo;  // 0x18
    StreamSoundInfo streamSoundInfo;      // 0x38
    StreamTrackInfo streamTrackInfo;      // 0x78
    u32 _f8 = 0xffffffff;                 // 0xf8
    u32 _fc = 0;                          // 0xfc
    u64 _100 = 0;                         // 0x100
    u8 _108 = 0;                          // 0x108
    u32 _10c = 0;                         // 0x10c
    u32 _110 = 0;                         // 0x110
    u32 _114;                             // 0x114
    const void* waveData = nullptr;       // 0x118
    u8 _120 = 0;                          // 0x120
    u32 _124 = 0;                         // 0x124
    u32 priority = 0x7f;                  // 0x128
    u32 _12c;                             // 0x12c
    u8 _130 = 0;                          // 0x130
    u64 _138 = 0;                         // 0x138
    u32 _140 = 0;                         // 0x140
    u32 _144 = 0;                         // 0x144
    u32 _148 = 0;                         // 0x148
    u32 _14c = 0;                         // 0x14c
};
static_assert(sizeof(SoundStartable::StartInfo) == 0x150,
              "nn::atk::SoundStartable::StartInfo size");

}  // namespace nn::atk
