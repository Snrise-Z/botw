#pragma once

#include <basis/seadTypes.h>

#include "aal/AudioMetaReader.h"

namespace aal {

class MarkerInfo;
class StreamTrack;

/// Resolved information for a single audio asset.
class AssetInfo {
public:
    struct LoopInfo {
        bool isLoop;    // 0x00
        u32 loopStart;  // 0x04
        u32 loopEnd;    // 0x08
    };

    AssetInfo();

    void setup(const void* data, AudioMetaReader* reader);
    bool isValid() const;
    bool getStreamFilePath(sead::BufferedSafeStringBase<char>* out) const;
    bool getTrackParam(StreamTrack* track, int index) const;
    bool getLoopInfo(LoopInfo* info) const;
    bool getMarkerInfo(MarkerInfo* info) const;
    void addOffsetToPosition(int offset, int start, int end) const;

    const void* mData;        // 0x00
    AudioMetaReader mReader;  // 0x08
    u8 mCategory;             // 0x10
    bool mIsLoop;             // 0x11
    u8 _12[6];                // 0x12
    const void* _18;          // 0x18
};
static_assert(sizeof(AssetInfo) == 0x20, "aal::AssetInfo size mismatch");

}  // namespace aal
