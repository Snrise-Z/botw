#include "Game/UI/uiHeroPathTrackLoader.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::ui {

namespace {

/// Wraps a (block, record, position) track point index so that each component is in range,
/// carrying overflow/underflow into the next component.
void wrapTrackIndex(s32& block, s32& record, s32& pos) {
    while (pos > 299 || pos < 0) {
        if (pos > 299) {
            pos -= 300;
            ++record;
        } else {
            pos += 300;
            --record;
        }
    }
    while (record > 47 || record < 0) {
        if (record > 47) {
            record -= 48;
            ++block;
        } else {
            record += 48;
            --block;
        }
    }

    if (block > 31) {
        block = 31;
        record = 47;
        pos = 299;
    } else if (block < 0) {
        block = 0;
        record = 0;
        pos = 0;
    }
}

}  // namespace

bool HeroPathTrackLoader::sUseTrackBlockPath = false;

KSYS_ALWAYS_INLINE inline void HeroPathTrackLoader::resetTrackPoints() {
    mPoints.fill(0);
    mPointFlags.fill(0);
    mPointCount = 0;

    s32 i = 31;
    while (i >= 0 && !mTrackBlocks[i])
        --i;

    mLastBlockIndex = (i < 0) ? 0 : static_cast<u8>(i);
}

// NON_MATCHING: the index wrapping loops compile to conditional negations instead of the
// original's explicit +/- branches, and the track block search loop is unrolled by two.
// The logic is identical.
void HeroPathTrackLoader::buildFromTrackBlocks() {
    if (!loadTrackBlockFiles()) {
        resetTrackPoints();
        unloadTrackBlocksAndSyncPlayReportTrack();
        return;
    }

    if (sUseTrackBlockPath) {
        // Use the whole path recorded in the last loaded track block.
        s32 i = 32;
        s32 block;
        while (true) {
            block = i - 1;
            if (block < 0) {
                resetTrackPoints();
                unloadTrackBlocksAndSyncPlayReportTrack();
                return;
            }

            i = block;
            if (mTrackBlocks[block])
                break;
        }

        const TrackBlock* tb = mTrackBlocks[block];
        copyTrackPoints(0, 0, 0, block, tb->mRecordIndex, tb->mPointCount - 1);
        buildTrackPoints();
        unloadTrackBlocksAndSyncPlayReportTrack();
        return;
    }

    const s32 playTime = ksys::gdt::getFlag_PlayReport_PlayTime();
    if (playTime == 0) {
        resetTrackPoints();
        unloadTrackBlocksAndSyncPlayReportTrack();
        return;
    }

    s32 saveBlock;
    s32 saveRecord;
    s32 savePos;
    if (ksys::gdt::getFlag_PosTrackEndPointBlockNumber() != 0 ||
        ksys::gdt::getFlag_PosTrackEndPointRecordIndex() != 0 ||
        ksys::gdt::getFlag_PosTrackEndPointPosIndex() != 0) {
        const s32 blockNumber = ksys::gdt::getFlag_PosTrackEndPointBlockNumber();
        for (saveBlock = 0; saveBlock < 32; ++saveBlock) {
            const TrackBlock* tb = mTrackBlocks[saveBlock];
            if (tb && tb->mBlockNumber == blockNumber)
                break;
        }

        if (saveBlock >= 32) {
            resetTrackPoints();
            unloadTrackBlocksAndSyncPlayReportTrack();
            return;
        }

        saveRecord = ksys::gdt::getFlag_PosTrackEndPointRecordIndex();
        savePos = ksys::gdt::getFlag_PosTrackEndPointPosIndex() - 1;
        wrapTrackIndex(saveBlock, saveRecord, savePos);
    } else {
        if (!findTrackPointNearestSavePos(playTime, &saveBlock, &saveRecord, &savePos)) {
            resetTrackPoints();
            unloadTrackBlocksAndSyncPlayReportTrack();
            return;
        }
    }

    // The track point that the play time corresponds to.
    s32 timeBlock = playTime / 29040;
    s32 t = (playTime * 600) / 605 - timeBlock * 28800;
    s32 timeRecord = t / 600;
    s32 timePos = (t - timeRecord * 600) / 2;
    wrapTrackIndex(timeBlock, timeRecord, timePos);

    s32 startBlock = saveBlock - timeBlock;
    s32 startRecord = saveRecord - timeRecord;
    s32 startPos = savePos - timePos;
    wrapTrackIndex(startBlock, startRecord, startPos);

    if (findTrackPointNearby(startBlock, startRecord, startPos, saveBlock)) {
        s32 deltaBlock = saveBlock - startBlock;
        s32 deltaRecord = saveRecord - startRecord;
        s32 deltaPos = savePos - startPos;
        wrapTrackIndex(deltaBlock, deltaRecord, deltaPos);

        s32 last = 31;
        while (last >= 0 && !mTrackBlocks[last])
            --last;

        if (last < 0)
            mLastBlockIndex = 0;
        else
            mLastBlockIndex = static_cast<u8>(last + 1 - deltaBlock -
                                              ((deltaRecord > 0 || deltaPos > 0) ? 1 : 0));

        copyTrackPoints(startBlock, startRecord, startPos, saveBlock, saveRecord, savePos);
        buildTrackPoints();
    } else {
        resetTrackPoints();
    }

    unloadTrackBlocksAndSyncPlayReportTrack();
}

}  // namespace uking::ui
