#pragma once

#include <container/seadSafeArray.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// A loaded track block file ("trackblockNN.sav").
///
/// A block stores the player's recorded positions for a period of time. Its layout is shared with
/// ksys::PlayerTrackReporter::Block: a header followed by 48 records of 300 packed positions each.
struct TrackBlock {
    u8 mSeq;          // 0x00
    u8 mBlockNumber;  // 0x01
    u8 mRecordIndex;  // 0x02
    u8 _3;            // 0x03
    u16 mPointCount;  // 0x04
    u16 _6;           // 0x06
    u32 mFlags;       // 0x08
    u8 _c[0x34];      // 0x0c

    struct Record {
        s32 mPlayTime;                          // 0x00
        s32 mAllPlayTime;                       // 0x04
        u32 _8;                                 // 0x08
        u32 _c;                                 // 0x0c
        sead::SafeArray<u32, 300> mPosIndices;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(Record, 0x4c0);

    sead::SafeArray<Record, 0x30> mRecords;  // 0x40
    u8 _e440[0x40];                          // 0xe440
};
KSYS_CHECK_SIZE_NX150(TrackBlock, 0xe480);

}  // namespace uking::ui
