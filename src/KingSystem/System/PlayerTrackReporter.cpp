#include "KingSystem/System/PlayerTrackReporter.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/gamePlayReport.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/System/PlayReportMgr.h"
#include "KingSystem/System/ProductReporter.h"
#include "KingSystem/System/StageInfo.h"

namespace ksys {

PlayerTrackReporter::PlayerTrackReporter() = default;

PlayerTrackReporter::~PlayerTrackReporter() {
    if (mBuffer) {
        delete[] mBuffer;
        mBuffer = nullptr;
        mCapacity = 0;
        mStart = 0;
        mLength = 0;
    }
}

void PlayerTrackReporter::init(sead::Heap* heap) {
    auto* buffer = new (heap, 0x40, std::nothrow) Block[4];
    if (!buffer)
        return;

    for (int i = 0; i < 4; ++i)
        buffer[i].mFlags = 0;

    mLength = 0;
    mBuffer = buffer;
    mCapacity = 4;
    mStart = 0;
}

// NON_MATCHING: only register allocation differs from the original (mLength/block pointer live in
// different registers and the allocator rematerialises the 0x2f record index); the instruction
// sequences and the function size are identical.
void PlayerTrackReporter::setPosTrackEnd() {
    mFrameCounter++;
    if (mFrameCounter != 2)
        return;

    mFrameCounter = 0;

    if (mState != 1)
        return;

    if (mLength == 0)
        return;

    auto* player_link = PlayReportMgr::instance()->getPlayerLink();
    if (!player_link)
        return;

    act::ActorLinkConstDataAccess accessor;
    player_link->getActorViaAccessor(&accessor);

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    u32 status = uking::convertPositionToInt({s32(mtx.m[0][3]), s32(mtx.m[2][3])});

    if (StageInfo::getCurrentMapType() == "MainField")
        status |= 0x80000000;

    if (player_link->isRiding())
        status |= 0x40000000;

    if (mPendingGameOver) {
        status |= 0x20000000;
        mPendingGameOver = false;
    }

    if (mPendingWarp) {
        status |= 0x10000000;
        mPendingWarp = false;
    }

    if (mPendingLoad) {
        status |= 0x08000000;
        mPendingLoad = false;
    }

    Block* block;
    if (mLength < 1) {
        block = mBuffer;
    } else {
        // The index is computed with wrap-around semantics; the unsigned arithmetic also prevents
        // the compiler from reassociating the subtraction with the bounds check.
        s32 index = s32(u32(mStart) + u32(mLength) - 1);
        if (index >= mCapacity)
            index -= mCapacity;
        block = &mBuffer[index];
    }

    if (block->mRecordIndex == 0x2f && block->mPosCount == 300) {
        if (mLength >= mCapacity) {
            block->mFlags |= 2;
            return;
        }

        const s32 old_length = mLength;
        mLength = old_length + 1;

        s32 index = mStart + old_length;
        if (index >= mCapacity)
            index -= mCapacity;

        Block* new_block = &mBuffer[index];
        new_block->mSeq = (block->mSeq + 1) & 0x1f;
        new_block->mBlockNumber = block->mBlockNumber + 1;
        new_block->mRecordIndex = 0;
        new_block->mPosCount = 0;
        new_block->mFlags = 0x11;
        block = new_block;
    }

    Record* record;
    bool is_new_record;
    if (block->mPosCount == 300) {
        block->mRecordIndex = block->mRecordIndex + 1;
        record = &block->mRecords[block->mRecordIndex];
        block->mPosCount = 0;
        is_new_record = true;
    } else {
        record = &block->mRecords[block->mRecordIndex];
        is_new_record = block->mPosCount == 0 && block->mRecordIndex == 0;
    }

    if (is_new_record) {
        record->mPlayTime = PlayReportMgr::instance()->getReporter()->getPlayTime();
        record->mAllPlayTime = PlayReportMgr::instance()->getReporter()->getAllPlayTime();
    }

    if (PlayReportMgr::instance()->getReporter()->getPlayTime() <= 9) {
        if (!mShortPlayTime) {
            status = 0xfbffdfff;
            mShortPlayTime = true;
        }
    } else {
        mShortPlayTime = false;
    }

    record->mPosIndices[block->mPosCount++] = status;

    gdt::Manager::instance()->setS32(block->mBlockNumber,
                                     PlayReportMgr::instance()->getReporter()->getGameDataHandle(
                                         PlayReportKey::PosTrackEndPointBlockNumber));
    gdt::Manager::instance()->setS32(block->mRecordIndex,
                                     PlayReportMgr::instance()->getReporter()->getGameDataHandle(
                                         PlayReportKey::PosTrackEndPointRecordIndex));
    gdt::Manager::instance()->setS32(block->mPosCount,
                                     PlayReportMgr::instance()->getReporter()->getGameDataHandle(
                                         PlayReportKey::PosTrackEndPointPosIndex));
}

}  // namespace ksys
