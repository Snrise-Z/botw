#include "Game/UI/uiHeroPathTrackLoader.h"

#include <cstring>
#include <filedevice/seadFileDeviceMgr.h>
#include <heap/seadExpHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include "Game/AOC/aocHardModeManager.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSaveMgr.h"
#include "KingSystem/System/PlayReportMgr.h"
#include "KingSystem/System/ProductReporter.h"

namespace uking::ui {

namespace {

/// Wraps a (block, record, position) track point index so that each component is in range,
/// carrying overflow/underflow into the next component.
void wrapTrackIndex(s32& block, s32& record, s32& pos) {
    for (;;) {
        if (pos > 299) {
            pos -= 300;
            ++record;
        } else if (pos < 0) {
            pos += 300;
            --record;
        } else {
            break;
        }
    }
    for (;;) {
        if (record > 47) {
            record -= 48;
            ++block;
        } else if (record < 0) {
            record += 48;
            --block;
        } else {
            break;
        }
    }
    for (;;) {
        if (block > 31) {
            block = 31;
            record = 47;
            pos = 299;
        } else if (block < 0) {
            block = 0;
            record = 0;
            pos = 0;
        } else {
            break;
        }
    }
}

/// The number of points a track block can hold.
constexpr s32 cPointsPerBlock = 0x38400;

/// The number of points that are discarded when the work buffers are compacted.
constexpr s32 cPointCompactionShift = 7200;

/// Number of points per map grid cell, used when encoding a point.
constexpr s32 cPointsPerMapCell = 150;

/// Encodes a hero path point. @return whether the point is within the encodable range.
bool encodeHeroPathPoint(f32 x, f32 y, bool flag, u32* out_value, u8* out_flags) {
    const s32 ix = static_cast<s32>(x);
    const s32 iy = static_cast<s32>(y);

    const s32 ax = sead::Mathi::abs(ix);
    const s32 ay = sead::Mathi::abs(iy);

    s32 x_field = ax & 0x1fff;
    if (x < 0.0f)
        x_field |= 0x2000;

    s32 y_field = ay & 0xfff;
    if (y < 0.0f)
        y_field |= 0x1000;

    const s32 map_index = (iy + 4000) / cPointsPerMapCell + ((ix + 5000) / cPointsPerMapCell) * 54;
    if (map_index & 0xf000)
        return false;

    u32 value = static_cast<u32>(y_field) | (static_cast<u32>(x_field) << 13);
    if (flag)
        value |= 0x8000000;
    value |= static_cast<u32>(map_index) << 28;

    *out_value = value;
    *out_flags = static_cast<u8>(map_index >> 4);
    return true;
}

/// Decodes the map coordinates of a packed hero path point.
void decodeHeroPathPoint(u32 point, s32* out_x, s32* out_y) {
    s32 x = static_cast<s32>(point >> 13 & 0x1fff);
    if (point & 0x4000000)
        x = -x;
    s32 y = static_cast<s32>(point & 0xfff);
    if (point & 0x1000)
        y = -y;

    *out_x = x;
    *out_y = y;
}

/// Reads the coordinates of the last recorded point.
/// @return whether the point was recorded and could be decoded.
bool decodeLastPoint(const sead::Buffer<u32>& points, s32 count, s32* out_x, s32* out_y) {
    if (count <= 0)
        return false;

    decodeHeroPathPoint(points[count - 1], out_x, out_y);
    return true;
}

/// The number of track blocks that can be loaded at once.
constexpr s32 cTrackBlockCount = 32;

/// The value recorded for a point that does not hold a position.
constexpr u32 cDummyTrackPoint = 0xfbffdfff;

/// The number of frames a track record covers.
constexpr s32 cRecordPlayTimeSpan = 605;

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

KSYS_ALWAYS_INLINE inline s32 HeroPathTrackLoader::findLastTrackBlock() const {
    s32 i = cTrackBlockCount;
    while (--i >= 0) {
        if (mTrackBlocks[i])
            return i;
    }
    return -1;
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

HeroPathTrackLoader::~HeroPathTrackLoader() {
    mPoints.freeBuffer();
    mPointFlags.freeBuffer();

    if (mWorkHeap) {
        mWorkHeap->destroy();
        mWorkHeap = nullptr;
    }

    mPointCount = 0;
}

void HeroPathTrackLoader::calcLoad() {
    if (mState == 1) {
        mState = 2;
    } else if (mState == 2) {
        buildFromTrackBlocks();
    } else if (mState == 3) {
        mState = 0;
    }
}

bool HeroPathTrackLoader::isIdle() const {
    return mState == 0;
}

void HeroPathTrackLoader::createWorkHeap(sead::Heap* heap) {
    if (mState != 0)
        return;

    if (mWorkHeap) {
        mPoints.freeBuffer();
        mPointFlags.freeBuffer();
        mWorkHeap->destroy();
        mWorkHeap = nullptr;
        mPointCount = 0;
    }

    mPoints.tryAllocBuffer(cPointsPerBlock, heap, 4);
    mPointFlags.tryAllocBuffer(cPointsPerBlock, heap, 4);

    mWorkHeap = sead::ExpHeap::create(0x227100, "FootPrintWorkHeap", heap, 8,
                                      sead::Heap::cHeapDirection_Reverse, false);
    mState = 1;
}

void HeroPathTrackLoader::recreateWorkHeap() {
    if (mState != 0)
        return;

    if (mWorkHeap) {
        mWorkHeap->destroy();
        mWorkHeap = nullptr;
        mPointCount = 0;
    }

    if (!mPoints.isBufferReady() || !mPointFlags.isBufferReady())
        return;

    mWorkHeap = sead::ExpHeap::create(0x227100, "FootPrintWorkHeap", getHeap(), 8,
                                      sead::Heap::cHeapDirection_Reverse, false);
    mState = 1;
}

// NON_MATCHING: the compiler merges the identical track block release of both branches into a
// single call that is scheduled before the branch; the same files are loaded either way.
bool HeroPathTrackLoader::loadTrackBlockFiles() {
    const bool hard_mode =
        aoc::HardModeManager::instance() &&
        aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode);
    const s32 block_count = hard_mode ? ksys::gdt::getFlag_TrackBlockFileNumber_Hard() :
                                        ksys::gdt::getFlag_TrackBlockFileNumber();

    TrackBlock* block = loadTrackBlockFile(block_count);
    if (!block)
        return false;

    const u8 block_number = block->mBlockNumber;
    s32 first;
    if (block_number >= 32) {
        sead::FileDeviceMgr::instance()->unload(reinterpret_cast<u8*>(block));
        if (block_count >= 31) {
            for (s32 i = 0; i < block_count; ++i) {
                block = loadTrackBlockFile(i);
                if (!block)
                    return false;
                mTrackBlocks[i] = block;
            }
            return true;
        }
        first = block_count + 1;
    } else {
        sead::FileDeviceMgr::instance()->unload(reinterpret_cast<u8*>(block));
        if (block_count < 0) {
            first = 0;
        } else {
            for (s32 i = 0; i < block_count; ++i) {
                block = loadTrackBlockFile(i);
                if (!block)
                    return false;
                mTrackBlocks[i] = block;
            }
            return true;
        }
    }

    for (s32 i = 0; i < 32; ++i) {
        s32 index = first + i;
        if (index > 31)
            index -= 32;
        block = loadTrackBlockFile(index);
        if (!block)
            return false;
        mTrackBlocks[i] = block;
    }
    return true;
}

// NON_MATCHING: register allocation differs, and the repeated player track reporter lookups are
// cached in a local instead of being reloaded; the resulting reporter state is identical.
void HeroPathTrackLoader::unloadTrackBlocksAndSyncPlayReportTrack() {
    for (s32 i = 0; i < 32; ++i) {
        if (mTrackBlocks[i]) {
            sead::FileDeviceMgr::instance()->unload(reinterpret_cast<u8*>(mTrackBlocks[i]));
            mTrackBlocks[i] = nullptr;
        }
    }

    const bool hard_mode =
        aoc::HardModeManager::instance() &&
        aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode);
    const s32 block_count = hard_mode ? ksys::gdt::getFlag_TrackBlockFileNumber_Hard() :
                                        ksys::gdt::getFlag_TrackBlockFileNumber();
    TrackBlock* block = loadTrackBlockFile(block_count);

    auto* reporter = ksys::PlayReportMgr::instance() ?
                         ksys::PlayReportMgr::instance()->getPlayerTrackReporter() :
                         nullptr;

    if (block) {
        if (reporter && reporter->mLength == 0) {
            ksys::PlayerTrackReporter::Block* dest = nullptr;
            if (reporter->mLength == 0) {
                if (reporter->mCapacity >= 1) {
                    reporter->mLength = 1;
                    s32 index = reporter->mStart;
                    if (index >= reporter->mCapacity)
                        index -= reporter->mCapacity;
                    dest = &reporter->mBuffer[index];
                }
            } else {
                s32 index = reporter->mStart + reporter->mLength - 1;
                if (index >= reporter->mCapacity)
                    index -= reporter->mCapacity;
                dest = &reporter->mBuffer[index];
            }
            if (dest) {
                memcpy(dest, block, sizeof(TrackBlock));
                reporter->mState = 1;
            }
        }
    } else {
        if (reporter) {
            reporter->mStart = reporter->mCapacity - 1;
            reporter->mLength = 1;
            auto* new_block = &reporter->mBuffer[reporter->mStart];
            new_block->mSeq = 0;
            new_block->mBlockNumber = 0;
            new_block->mRecordIndex = 0;
            new_block->mPosCount = 0;
            new_block->mFlags = 1;
            reporter->mState = 1;
        }
    }

    if (block)
        sead::FileDeviceMgr::instance()->unload(reinterpret_cast<u8*>(block));

    if (mWorkHeap) {
        mWorkHeap->destroy();
        mWorkHeap = nullptr;
    }
    mState = 3;
}

// NON_MATCHING: only register allocation and instruction selection differ (the absolute value and
// the point bit packing are computed with equivalent expressions); the values are identical.
void HeroPathTrackLoader::recordPoint(f32 x, f32 y, bool flag) {
    if (!ksys::aoc::Manager::instance()->hasAoc2())
        return;

    if (mPointCount > 0) {
        s32 last_x;
        s32 last_y;
        decodeLastPoint(mPoints, mPointCount, &last_x, &last_y);
        if (static_cast<s32>(x) == last_x && static_cast<s32>(y) == last_y) {
            if (!flag)
                return;
            --mPointCount;
        }
    }

    if (static_cast<s32>(x) == 0 && static_cast<s32>(y) == 0 && !flag)
        return;
    if (static_cast<s32>(x) == -0x60 && static_cast<s32>(y) == 0x140 && !flag)
        return;

    u32 value;
    u8 flags;
    if (!encodeHeroPathPoint(x, y, flag, &value, &flags))
        return;

    if (mPointCount >> 10 > 0xe0) {
        const s32 count = mPoints.size() - cPointCompactionShift;
        for (s32 i = 0; i < count; ++i) {
            mPoints[i] = mPoints[i + cPointCompactionShift];
            mPointFlags[i] = mPointFlags[i + cPointCompactionShift];
        }
        mPointCount -= cPointCompactionShift;
    }

    mPointFlags[mPointCount] = flags;
    mPoints[mPointCount] = value;
    ++mPointCount;

    if (mDirty)
        mDirty = false;
}

// NON_MATCHING: only register allocation and instruction selection differ (the absolute value and
// the point bit packing are computed with equivalent expressions); the values are identical.
void HeroPathTrackLoader::appendPoint(f32 x, f32 y, bool flag) {
    if (!ksys::aoc::Manager::instance()->hasAoc2())
        return;

    if (mPointCount > 0) {
        s32 last_x;
        s32 last_y;
        decodeLastPoint(mPoints, mPointCount, &last_x, &last_y);
        if (static_cast<s32>(x) == last_x && static_cast<s32>(y) == last_y)
            return;
    }

    if (static_cast<s32>(x) == 0 && static_cast<s32>(y) == 0)
        return;
    if (static_cast<s32>(x) == -0x60 && static_cast<s32>(y) == 0x140)
        return;

    u32 value;
    u8 flags;
    if (!encodeHeroPathPoint(x, y, flag, &value, &flags))
        return;

    if (mPointCount >> 10 > 0xe0) {
        const s32 count = mPoints.size() - cPointCompactionShift;
        for (s32 i = 0; i < count; ++i) {
            mPoints[i] = mPoints[i + cPointCompactionShift];
            mPointFlags[i] = mPointFlags[i + cPointCompactionShift];
        }
        mPointCount -= cPointCompactionShift;
        mPointFlags[mPointCount] = flags;
        mPoints[mPointCount] = value;
        ++mPointCount;
        if (mDirty)
            mDirty = false;
        return;
    }

    mPointFlags[mPointCount] = flags;
    mPoints[mPointCount] = value;
    if (!mDirty)
        mDirty = true;
}

// NON_MATCHING: only scheduling and stack layout differ: the compiler hoists part of the buffer
// index wrap into the non-empty branch instead of sharing one wrap for both branches, and writes
// the empty block's header fields in a different order; the values written are identical.
void HeroPathTrackLoader::initPlayerTrackReporterFromTrackBlock(sead::Heap* heap) {
    mWorkHeap = sead::ExpHeap::create(0x11170, "FootPrintWorkHeap", heap, 8,
                                      sead::Heap::cHeapDirection_Reverse, false);

    const bool hard_mode =
        aoc::HardModeManager::instance() &&
        aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode);
    const s32 block_count = hard_mode ? ksys::gdt::getFlag_TrackBlockFileNumber_Hard() :
                                        ksys::gdt::getFlag_TrackBlockFileNumber();

    TrackBlock* block = loadTrackBlockFile(block_count);
    if (block) {
        if (ksys::PlayReportMgr::instance() &&
            ksys::PlayReportMgr::instance()->getPlayerTrackReporter() &&
            ksys::PlayReportMgr::instance()->getPlayerTrackReporter()->mLength == 0) {
            ksys::PlayerTrackReporter* reporter =
                ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
            ksys::PlayerTrackReporter::Block* dest = nullptr;
            if (reporter->mLength == 0) {
                if (reporter->mCapacity >= 1) {
                    reporter->mLength = 1;
                    s32 index = reporter->mStart;
                    if (index >= reporter->mCapacity)
                        index -= reporter->mCapacity;
                    dest = &reporter->mBuffer[index];
                }
            } else {
                s32 index = reporter->mStart + reporter->mLength - 1;
                if (index >= reporter->mCapacity)
                    index -= reporter->mCapacity;
                dest = &reporter->mBuffer[index];
            }
            if (dest) {
                memcpy(dest, block, sizeof(TrackBlock));
                ksys::PlayReportMgr::instance()->getPlayerTrackReporter()->mState = 1;
            }
        }

        sead::FileDeviceMgr::instance()->unload(reinterpret_cast<u8*>(block));
    } else {
        if (ksys::PlayReportMgr::instance() &&
            ksys::PlayReportMgr::instance()->getPlayerTrackReporter()) {
            ksys::PlayerTrackReporter* reporter =
                ksys::PlayReportMgr::instance()->getPlayerTrackReporter();
            reporter->mStart = reporter->mCapacity - 1;
            reporter->mLength = 1;
            ksys::PlayerTrackReporter::Block* new_block = &reporter->mBuffer[reporter->mStart];
            new_block->mSeq = 0;
            new_block->mBlockNumber = 0;
            new_block->mPosCount = 0;
            new_block->mRecordIndex = 0;
            new_block->mFlags = 1;
            reporter->mState = 1;
        }
    }

    if (mWorkHeap) {
        mWorkHeap->destroy();
        mWorkHeap = nullptr;
    }
}

// NON_MATCHING: the compiler places the temporary path string and the load argument at different
// stack offsets (which shifts the offsets visible throughout the function) and merges the
// initialisation of two adjacent load argument fields into one write; the path and the load
// argument contents are identical.
TrackBlock* HeroPathTrackLoader::loadTrackBlockFile(s32 index) {    sead::FormatFixedSafeString<64> path("%s://tracker/trackblock%02d.sav",
                                         ksys::gdt::SaveMgr::instance()->getSavePath().cstr(),
                                         index);

    const bool hard_mode =
        aoc::HardModeManager::instance() &&
        aoc::HardModeManager::instance()->checkFlag(aoc::HardModeManager::Flag::EnableHardMode);
    if (hard_mode) {
        path.format("%s://tracker/trackblock_hard%02d.sav",
                    ksys::gdt::SaveMgr::instance()->getSavePath().cstr(), index);
    }

    sead::FileDevice::LoadArg arg;
    arg.path = path;
    arg.heap = mWorkHeap;
    return reinterpret_cast<TrackBlock*>(sead::FileDeviceMgr::instance()->tryLoad(arg));
}

// NON_MATCHING: (filled in later)
bool HeroPathTrackLoader::findTrackPointNearestSavePos(s32 playTime, s32* block, s32* record,
                                                       s32* pos) {
    const s32 last_block = findLastTrackBlock();
    if (last_block < 0)
        return false;

    // Start from the most recent point: the end of the last loaded track block.
    *block = last_block;
    const TrackBlock* last = mTrackBlocks[last_block];
    if (!last)
        return false;
    *record = last->mRecordIndex;
    *pos = last->mPointCount - 1;
    wrapTrackIndex(*block, *record, *pos);

    sead::Vector3f save_pos;
    ksys::gdt::getFlag_PlayerSavePos(&save_pos);
    const s32 save_x = static_cast<s32>(save_pos.x);
    const s32 save_depth = static_cast<s32>(save_pos.z);

    s32 best_block = *block;
    s32 best_record = *record;
    s32 best_pos = *pos;

    s32 start_x;
    s32 start_y;
    decodeHeroPathPoint(mTrackBlocks[best_block]->mRecords[best_record].mPosIndices[best_pos],
                        &start_x, &start_y);
    const s32 start_dx = start_x - save_x;
    const s32 start_dy = start_y - save_depth;
    f32 best_dist = static_cast<f32>(start_dx * start_dx + start_dy * start_dy);

    const char* map_type_str;
    ksys::gdt::getFlag_PlayerSavePosMapType(&map_type_str);
    sead::FixedSafeString<64> map_type;
    map_type.copy(map_type_str);
    const bool on_main_field = map_type == "MainField";

    for (s32 i = findLastTrackBlock(); i >= 0; --i) {
        const TrackBlock* tb = mTrackBlocks[i];
        if (!tb)
            return false;

        for (s32 r = tb->mRecordIndex; r >= 0; --r) {
            const s32 record_play_time = tb->mRecords[r].mPlayTime;
            if (record_play_time > playTime || record_play_time < playTime - cRecordPlayTimeSpan)
                continue;

            *block = i;
            *record = r;
            *pos = (playTime + 1 - record_play_time) / 2 - 1;
            wrapTrackIndex(*block, *record, *pos);

            // The record that is still being written only holds the first few points.
            if (i == last_block && r == tb->mRecordIndex && *pos >= tb->mPointCount)
                continue;

            if (!on_main_field) {
                wrapTrackIndex(*block, *record, *pos);
                return true;
            }

            const u32 point = mTrackBlocks[*block]->mRecords[*record].mPosIndices[*pos];
            if (static_cast<s32>(point) >= 0 || point == cDummyTrackPoint)
                continue;

            s32 point_x;
            s32 point_y;
            decodeHeroPathPoint(point, &point_x, &point_y);
            const s32 dx = point_x - save_x;
            const s32 dy = point_y - save_depth;
            const f32 dist = static_cast<f32>(dx * dx + dy * dy);
            if (dist < best_dist) {
                best_dist = dist;
                best_pos = *pos;
                best_block = *block;
                best_record = *record;
            }
        }
    }

    if (on_main_field) {
        // Use the recorded point that is the closest to the saved position.
        *block = best_block;
        *record = best_record;
        *pos = best_pos;
    } else {
        // No record covers the play time: use the most recent point instead.
        const s32 index = findLastTrackBlock();
        if (index < 0)
            return false;
        *block = index;
        const TrackBlock* tb = mTrackBlocks[index];
        if (!tb)
            return false;
        *record = tb->mRecordIndex;
        *pos = tb->mPointCount - 1;
    }

    wrapTrackIndex(*block, *record, *pos);
    return true;
}

}  // namespace uking::ui
