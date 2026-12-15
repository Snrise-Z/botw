#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include "Game/UI/uiTrackBlock.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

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

    /// Records @a x, @a y as a new hero path point.
    void recordPoint(f32 x, f32 y, bool flag);

    /// Adds @a x, @a y to the hero path without starting a new point.
    void appendPoint(f32 x, f32 y, bool flag);

    /// Creates the heap and buffers used while loading track blocks.
    void createWorkHeap(sead::Heap* heap);

    /// Recreates the work heap for a previously allocated buffer.
    void recreateWorkHeap();

    /// @return Whether the loader is currently idle.
    bool isIdle() const;

private:
    KSYS_ALWAYS_INLINE void resetTrackPoints();
    KSYS_ALWAYS_INLINE s32 findLastTrackBlock() const;
    bool loadTrackBlockFiles();
    TrackBlock* loadTrackBlockFile(s32 index);
    void initPlayerTrackReporterFromTrackBlock(sead::Heap* heap);
    void copyTrackPoints(s32 startBlock, s32 startRecord, s32 startPos, s32 endBlock, s32 endRecord,
                         s32 endPos);
    void buildTrackPoints();
    bool findTrackPointNearby(s32& block, s32& record, s32& pos, s32 endBlock, s32 endRecord);
    bool findTrackPointNearestSavePos(s32 playTime, s32* block, s32* record, s32* pos);
    void unloadTrackBlocksAndSyncPlayReportTrack();

    /// When set, the whole hero path is rebuilt from the loaded track blocks instead of starting
    /// from the player's saved position.
    static bool sUseTrackBlockPath;

    s32 mState = 0;                                 // 0x08
    sead::Buffer<u32> mPoints;                      // 0x10
    sead::Buffer<u8> mPointFlags;                   // 0x20
    s32 mPointCount = 0;                            // 0x30
    sead::Heap* mWorkHeap = nullptr;                // 0x38
    sead::SafeArray<TrackBlock*, 32> mTrackBlocks;  // 0x40
    u8 mLastBlockIndex = 0;                         // 0x140
    u8 mDirty = 0;                                  // 0x141
};
KSYS_CHECK_SIZE_NX150(HeroPathTrackLoader, 0x148);

}  // namespace uking::ui
