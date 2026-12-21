#pragma once

#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Utils/InitTimeInfo.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {
class HeroPathTrackLoader;
}

namespace uking {
class SaveSystem;
}

namespace ksys {

class PlayReport;

SEAD_ENUM(PlayReportKey, PlayReport_PlayTime , PlayReport_AllPlayTime , PlayReport_CtrlMode_Free , PlayReport_CtrlMode_Ext , PlayReport_CtrlMode_FullKey , PlayReport_CtrlMode_Handheld , PlayReport_CtrlMode_Console_Free , PlayReport_CtrlMode_Console_Ext , PlayReport_CtrlMode_Console_FullKey , PlayReport_PlayTime_Handheld , PlayReport_PlayTime_Console , PlayReport_AudioChannel_Mono , PlayReport_AudioChannel_Stereo , PlayReport_AudioChannel_5_1ch , PlayReport_AudioChannel_Other , PosTrackEndPointBlockNumber , PosTrackEndPointRecordIndex , PosTrackEndPointPosIndex)

struct WorkTimes {
    util::InitConstants _0;
    u32 rom;
    u32 scene;
};

// Records where the player ended up (warp point, game over position, ...) into the "position track"
// buffer that is uploaded by the NEX play report system.
class PlayerTrackReporter {
    friend class uking::ui::HeroPathTrackLoader;
    friend class uking::SaveSystem;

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

public:
    /// Returns the block at the given index of the ring buffer. Indexes that the reporter has not
    /// written yet refer to the first block.
    Block* getBlockByIndex(s32 index) {
        if (static_cast<u32>(index) >= static_cast<u32>(mLength))
            return mBuffer;

        s32 buffer_index = mStart + index;
        if (buffer_index >= mCapacity)
            buffer_index -= mCapacity;

        return &mBuffer[buffer_index];
    }

private:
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

enum class PanicReason {
    OverlayArenaFull = 0,
    HavokMainHeapFull = 1,
    ActorCreateHeapFull = 2,
    ResourceSHeapFull = 3,
    ResourceLHeapFull = 4,
    AudioHeapFull = 5,
    TextureHandleMgrSlow = 6,
};

class ProductReporter {
public:
    ProductReporter() : mSlot{this, &ProductReporter::initGameDataIterators} {}
    virtual ~ProductReporter();

    void init(sead::Heap* heap);
    void initGameDataIterators();
    void initGameDataIterators(gdt::Manager::ReinitEvent* event);
    void terminate();

    static bool getSomeBool();
    bool isEnabled() const;
    void setEnabled(bool enabled) { mEnabled = enabled; }

    sead::BitFlag32 getPanicReasons() const { return mPanicReasons; }
    void addPanicReason(PanicReason reason) { mPanicReasons.setBit(int(reason)); }
    void clearPanicReason() { mPanicReasons.makeAllZero(); }

    s32 getRomWorkTime() const;
    s32 getSceneWorkTime() const;
    void resetSceneWorkTime();

    void updateTimers();
    bool saveReport(PlayReport* playReport) const;
    bool incrementSceneAndRomWorkTime();

    s32 getPlayTime() const;
    s32 getAllPlayTime() const;
    s32 getCtrlModeFree() const;
    s32 getCtrlModeExt() const;
    s32 getCtrlModeFullKey() const;
    s32 getCtrlModeHandheld() const;
    s32 getCtrlModeConsoleFree() const;
    s32 getCtrlModeConsoleExt() const;
    s32 getCtrlModeConsoleFullKey() const;
    s32 getCtrlModePlayTimeHandheld() const;
    s32 getPlayTimeConsole() const;

    class Container {
    public:
        void init(sead::Heap* heap, u64 capacity, u64 itemSize) {
            auto* dataPointer = new (heap, 8, std::nothrow) u8[capacity * itemSize];
            if (dataPointer != nullptr) {
                mBuffer = dataPointer;
                mBufferLength = 0;
                mBufferCapacity = capacity;
            }
        }

    private:
        void* mBuffer = nullptr;
        u64 mBufferCapacity = 0;
        u32 mBufferLength = 0;
    };

    sead::Heap* getHeap() const { return mHeap; }

    PlayerTrackReporter* getPlayerTrackReporter() const { return mPlayerTrackReporter; }

    inline s32 getS32(s32 key) {
        s32 out = 0;
        gdt::Manager::instance()->getS32(mGameDataHandles[key], &out);
        return out;
    }

    gdt::FlagHandle getGameDataHandle(PlayReportKey key) const { return mGameDataHandles[key]; }

private:
    sead::BitFlag32 mPanicReasons = 0;

    Container mContainer1;
    Container mContainer2;
    Container mContainer3;
    Container mContainer4;

    f32 mNinetyTickTimer = 0;
    f32 mIncrementWorkTimesTimer = 0;
    f32 mCameraIdleTimer = 0;

    sead::Vector3f mPos = sead::Vector3f::zero;
    sead::Heap* mHeap;
    bool mIsInitalized = false;
    bool mEnabled = false;
    u32 mCtrlMode = 0;  // TODO: very likely an enum member
    PlayerTrackReporter* mPlayerTrackReporter = nullptr;
    sead::SafeArray<gdt::FlagHandle, PlayReportKey::size()> mGameDataHandles{};
    gdt::Manager::ReinitSignal::Slot mSlot;
};

}  // namespace ksys
