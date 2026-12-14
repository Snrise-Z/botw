#pragma once

#include <container/seadBuffer.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

/// A loaded track block file ("trackblockNN.sav").
///
/// A block stores the player's recorded positions for a period of time. Only the header fields
/// that the loader reads are modelled for now; the records follow after it.
struct TrackBlock {
    u8 _0;            // 0x00
    u8 mBlockNumber;  // 0x01
    u8 mRecordIndex;  // 0x02
    u8 _3;            // 0x03
    u16 mPointCount;  // 0x04
};

/// Loads the "hero path" (the player's position history drawn on the map) from the track block
/// files and turns it into a list of map cells.
class HeroPathTrackLoader {
public:
    HeroPathTrackLoader();
    virtual ~HeroPathTrackLoader();

    /// Advances the loader's state machine.
    void calcLoad();

    /// Rebuilds the hero path from the loaded track block files.
    void buildFromTrackBlocks();

private:
    KSYS_ALWAYS_INLINE void resetTrackPoints();
    bool loadTrackBlockFiles();
    void copyTrackPoints(s32 startBlock, s32 startRecord, s32 startPos, s32 endBlock, s32 endRecord,
                         s32 endPos);
    void buildTrackPoints();
    bool findTrackPointNearby(s32& block, s32& record, s32& pos, s32 endBlock);
    bool findTrackPointNearestSavePos(s32 playTime, s32* block, s32* record, s32* pos);
    void unloadTrackBlocksAndSyncPlayReportTrack();

    /// When set, the whole hero path is rebuilt from the loaded track blocks instead of starting
    /// from the player's saved position.
    static bool sUseTrackBlockPath;

    s32 mState = 0;                     // 0x08
    sead::Buffer<u32> mPoints;          // 0x10
    sead::Buffer<u8> mPointFlags;       // 0x20
    s32 mPointCount = 0;                // 0x30
    sead::Heap* mWorkHeap = nullptr;    // 0x38
    TrackBlock* mTrackBlocks[32] = {};  // 0x40
    u8 mLastBlockIndex = 0;             // 0x140
    u8 mDirty = 0;                      // 0x141
};
KSYS_CHECK_SIZE_NX150(HeroPathTrackLoader, 0x148);

}  // namespace uking::ui
