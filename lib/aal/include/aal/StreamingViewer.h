#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>

namespace aal {

/// Tracks the state of the currently streaming sound sources for debug reporting.
class StreamingViewer {
public:
    StreamingViewer();
    virtual ~StreamingViewer();

    void initialize(sead::Heap* heap);

    bool calc();

    u8 _8;              // 0x08
    bool mEnabled;      // 0x09
    u8 _a[2];           // 0x0a
    s32 mInstanceNum;   // 0x0c
    u8 _10[4];          // 0x10
    s32 mTrackNum;      // 0x14
    u8 _18[4];          // 0x18
    s32 mChannelNum;    // 0x1c
};

}  // namespace aal
