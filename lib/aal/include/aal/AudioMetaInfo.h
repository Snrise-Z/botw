#pragma once

#include <basis/seadTypes.h>

namespace aal {

/// Per-asset record in the "AMTA" info table.
///
/// The names of the loop range and of the stream track data come from
/// AssetInfo::getLoopInfo, AssetInfo::addOffsetToPosition and AssetInfo::getTrackParam, which read
/// those fields from this record.
struct AudioMetaInfo {
    u32 _00;             // 0x00
    u32 mNameHash;       // 0x04
    u32 mStringOffset;   // 0x08
    u32 _0c;             // 0x0c
    u8 mCategory;        // 0x10
    u8 _11;              // 0x11
    u8 _12;              // 0x12
    u8 mFlags;           // 0x13
    u32 mVolume;         // 0x14
    u32 mSampleRate;     // 0x18
    u32 mLoopStart;      // 0x1c
    u32 mLoopEnd;        // 0x20
    u32 _24;             // 0x24
    u32 mTrackData[16];  // 0x28 (8 stream tracks, 2 words each)
    f32 mAmplitudePeak;  // 0x68
};

}  // namespace aal
