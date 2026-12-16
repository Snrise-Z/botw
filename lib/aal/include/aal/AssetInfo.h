#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/AudioMetaReader.h"

namespace aal {

class MarkerInfo;
class IStreamFilePathProvider;

/// Resolved information for a single audio asset.
class AssetInfo {
public:
    struct LoopInfo {
        bool isLoop;    // 0x00
        u32 loopStart;  // 0x04
        u32 loopEnd;    // 0x08
    };

    /// Per-track data of a streamed asset; a track is a single channel group.
    struct StreamTrack {
        s32 channelCount;  // 0x00
        f32 volume;        // 0x04
    };

    AssetInfo();

    /// Generic flag of an asset, packed into its flag byte.
    enum Flag : u8 {
        Flag_Loop = 1 << 0,
        Flag_Stream = 1 << 1,
        Flag_IgnorePrefetch = 1 << 2,
    };

    void setup(const void* data, AudioMetaReader* reader);
    bool isValid() const;
    bool getStreamFilePath(sead::BufferedSafeStringBase<char>* out) const;
    bool getTrackParam(StreamTrack* track, int index) const;
    bool getLoopInfo(LoopInfo* info) const;
    bool getMarkerInfo(MarkerInfo* info) const;
    s32 addOffsetToPosition(int offset, int start, int end) const;

    bool isLoop() const { return (mFlags & Flag_Loop) != 0; }
    bool isStream() const { return (mFlags & Flag_Stream) != 0; }
    void setIgnorePrefetch(bool value) {
        mFlags = value ? mFlags | Flag_IgnorePrefetch : mFlags & ~Flag_IgnorePrefetch;
    }

    const void* mData;        // 0x00
    AudioMetaReader mReader;  // 0x08
    u8 mCategory;             // 0x10
    union {
        u8 mFlags;  // 0x11
        struct {
            bool mIsLoop : 1;          // 0x11
            bool mIsStream : 1;        // 0x11
            bool mIgnorePrefetch : 1;  // 0x11
            u8 mReservedFlags : 5;     // 0x11
        };
    };
    u8 _12[6];                                         // 0x12
    IStreamFilePathProvider* mStreamFilePathProvider;  // 0x18
};

KSYS_CHECK_SIZE_NX150(AssetInfo, 0x20);

}  // namespace aal
