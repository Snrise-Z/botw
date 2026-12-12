#pragma once

#include <basis/seadTypes.h>
#include <container/seadSafeArray.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {

// Records where the player ended up (warp point, game over position, ...) into the "position track"
// buffer that is uploaded by the NEX play report system.
class PlayerTrackReporter {
public:
    PlayerTrackReporter();
    virtual ~PlayerTrackReporter();

    void init(sead::Heap* heap);
    void setPosTrackEnd();

    void requestWarpEnd() { mPendingWarp = true; }
    void requestLoadEnd() { mPendingLoad = true; }
    void requestGameOverEnd() { mPendingGameOver = true; }

private:
    struct Record {
        s32 mPlayTime;                          // 0x00
        s32 mAllPlayTime;                       // 0x04
        u32 _8;                                 // 0x08
        u32 _c;                                 // 0x0c
        sead::SafeArray<u32, 300> mPosIndices;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(Record, 0x4c0);

    struct Block {
        u8 mSeq;                                 // 0x00
        u8 mBlockNumber;                         // 0x01
        u8 mRecordIndex;                         // 0x02
        u8 _3;                                   // 0x03
        u16 mPosCount;                           // 0x04
        u16 _6;                                  // 0x06
        u32 mFlags;                              // 0x08
        u8 _c[0x34];                             // 0x0c
        sead::SafeArray<Record, 0x30> mRecords;  // 0x40
        u8 _e440[0x40];                          // 0xe440
    };
    KSYS_CHECK_SIZE_NX150(Block, 0xe480);

    Block* mBuffer = nullptr;       // 0x08
    s32 mCapacity = 0;              // 0x10
    s32 mStart = 0;                 // 0x14
    s32 mLength = 0;                // 0x18
    u32 _1c;                        // 0x1c
    u32 mFrameCounter = 0;          // 0x20
    u32 mState = 0;                 // 0x24
    bool mPendingWarp = false;      // 0x28
    bool mPendingLoad = false;      // 0x29
    bool mPendingGameOver = false;  // 0x2a
    bool mShortPlayTime = false;    // 0x2b
};
KSYS_CHECK_SIZE_NX150(PlayerTrackReporter, 0x30);

}  // namespace ksys
