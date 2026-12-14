#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjList.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadAtomic.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace aal {

/// Tracks the state of the currently streaming sound sources for debug reporting.
class StreamingViewer : public sead::hostio::Node {
public:
    StreamingViewer();
    virtual ~StreamingViewer();

    void initialize(sead::Heap* heap);

    void calc();

    /// Marks that a streaming read from @p handle has started.
    void BeginRead(void* handle);
    /// Marks that a streaming read from @p handle has finished.
    void EndRead(void* handle);

    bool mIsPlayReportEnabled;  // 0x08 (set from PlayReportMgr::isEnabled())
    bool mEnabled;              // 0x09
    u8 _0a[2];                  // 0x0a
    s32 mInstanceNum;           // 0x0c
    s32 mStreamSoundCount;      // 0x10
    s32 mTrackNum;              // 0x14
    s32 mStreamTrackCount;      // 0x18
    s32 mChannelNum;            // 0x1c
    s32 mStreamChannelCount;    // 0x20

private:
    /// The state of a single streaming sound that is being tracked.
    struct Track {
        void reset() {
            mSoundId = 0;
            mWaveId = 0;
            mFlags = 0;
            mHandle = 0;
            mStatus = 0;
            mIsActive = false;
        }

        u32 mSoundId;    // 0x00
        u16 mWaveId;     // 0x04
        u16 mFlags;      // 0x06
        u32 mHandle;     // 0x08
        u8 mStatus;      // 0x0c
        bool mIsActive;  // 0x0d
    };

    /// One entry of the read handle table.
    struct ReadEntry {
        void* mHandle;  // 0x00
        u32 mIsEnd;     // 0x08
    };

    sead::ObjList<Track>* mTrackList;  // 0x28
    ReadEntry mReadEntries[32];        // 0x30
    sead::Atomic<s32> mReadCount;      // 0x230
    u32 mReadCountPeak;                // 0x234
    u32 mReadCountTotal;               // 0x238
};
KSYS_CHECK_SIZE_NX150(StreamingViewer, 0x240);

}  // namespace aal
