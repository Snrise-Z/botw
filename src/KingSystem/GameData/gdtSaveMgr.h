#pragma once

#include <basis/seadTypes.h>
#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <filedevice/seadFileDevice.h>
#include <heap/seadDisposer.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadMessageQueue.h>
#include "KingSystem/GameData/gdtFlag.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Resource/resArchiveFileDevice.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resResourceGameSaveData.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class DelegateThread;
class Thread;
}  // namespace sead

namespace uking {
class SaveSystem;
}

namespace ksys {
namespace res {
class GameSaveData;
}

namespace gdt {

class FlagBase;
class TriggerParam;

class SaveMgr {
    SEAD_SINGLETON_DISPOSER(SaveMgr)
    SaveMgr();
    virtual ~SaveMgr();

public:
    struct InitArg {
        sead::Heap* heap;
        /// Size of the dual heap that is created for the save manager.
        s32 heap_size;
        s32 buf_size;
        s32 buf_alignment;
        s32 size2;
        s32 thread_priority;
        /// Stack size of the save manager thread.
        s32 thread_stack_size;
        sead::CoreIdMask thread_affinity;
        sead::SafeString save_common_str = "save_common";
        sead::SafeString save_act_str = "save_act";
        bool is_demo = false;
        sead::SafeString save_rid_demo_dir;
        /// Secondary heap of the save manager's dual heap.
        sead::Heap* heap2 = nullptr;
        /// Extra capacity added to the save data buffer when a debug heap is available.
        u32 extra_buffer_size = 0;
        u32 _6c;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x70);

    void init(const InitArg& arg);
    void mountSaveData(const InitArg& arg);
    void loadGameSaveData();

    /// Bit indices into @a mFlags. Only the bits used by already decompiled code are named.
    enum class Flag : s32 {
        /// The album picture indices read from the save data have to be compacted.
        CompactAlbumPictureIndices = 4,
    };

    bool checkFlag(Flag flag) const { return mFlags.isOnBit(static_cast<s32>(flag)); }
    void setFlag(Flag flag, bool on) { mFlags.changeBit(static_cast<s32>(flag), on); }

    /// Returns whether a save data file is currently loaded.
    bool someCheck();

    /// Clears the flag that indicates that the save data file is loaded.
    void __auto3();
    /// Re-saves the value of the given flag to the save data file.
    void someCheck_0(gdt::FlagBase* flag);
    /// Saves the value of the given S32 flag to the save data file.
    void someStuff(gdt::FlagBase* flag);
    /// Writes the value of every flag that has a pending copy record into the save data buffer.
    void saveChangedFlags();
    /// Fills in the type and index of every savedata file flag from the trigger parameter.
    void loadFlagValuesFromTriggerParam(TriggerParam* param);
    /// Starts tracking the flag with the given name for save number changes.
    void __auto8(const sead::SafeString& name);

    /// Enables change-only mode for the game data manager and stores the given save number.
    bool enableGdtMgrChangeOnlyMode(s32 save_number);

    /// Copies an album picture into the save buffer and queues it for writing.
    bool saveAlbumPicture(const sead::SafeString& name, const u8* data, s32 data_size,
                          s32 buffer_size);
    /// Copies a JPEG image into the save buffer and queues it for writing.
    bool saveJpegToFile(const sead::SafeString& name, const u8* data, s32 data_size,
                        s32 buffer_size);
    /// Copies a track block file into the save buffer and queues it for writing.
    /// The body (0x7100e0461c) has not been decompiled yet; only its signature is known.
    bool saveTrackBlockFile(const sead::SafeString& name, const u8* data, s32 data_size,
                            s32 buffer_size);

    /// Loads the track block file at @a path into @a buffer.
    /// The body (0x7100e04968) has not been decompiled yet; only its signature is known.
    bool loadTrackBlockFile(const sead::SafeString& path, u8* buffer, s32 size);

    /// Requests loading the save file at @a path for the given save number.
    /// @param load_flag   sets an extra load mode bit and clears an internal mode byte
    /// @param manager_flag  sets the corresponding save manager flag bit
    /// The body (0x7100e04af4) has not been decompiled yet; only its signature is known.
    bool beginLoadSaveFile(s32 save_number, const sead::SafeString& path, bool load_flag,
                           bool manager_flag);

    /// Completes the load that is in progress: applies the loaded flag changes, emits the
    /// after-load signal and makes the save manager idle again.
    /// @return false while the save manager is still busy
    /// The body (0x7100e04cb0) has not been decompiled yet; only its signature is known.
    bool completeLoad();

    /// Returns whether the file at @a path exists on the save file device.
    /// The body (0x7100e0402c) has not been decompiled yet; only its signature is known.
    bool fileExistsOnSaveDevice(const sead::SafeString& path);

    /// Starts writing the save slot data for the given save slot number.
    /// The body (0x7100e04144) has not been decompiled yet; only its signature is known.
    bool beginSaveSlotWrite(s32 save_slot_number);

    /// Stores the caption picture size in the save data buffer.
    /// The body (0x7100e089f0) has not been decompiled yet; only its signature is known.
    void setCaptionPictSize(s32 size);

    /// Registers the game save data resource factory and loads the save data format definition.
    void registerGameSavedataFactoryAndLoad();

    /// The name of the file device that holds the save data (used as a path prefix and as the
    /// device name for FileDeviceMgr lookups).
    const sead::SafeString& getSavePath() const { return mSavePath; }

    /// Returns the delegate the save system registered for auto save requests, if any.
    sead::IDelegate2R<bool, bool, bool>* getRequestAutoSaveDelegate() const {
        return mRequestAutoSaveDelegate;
    }

private:
    friend class uking::SaveSystem;

    void SaveMgrThread(sead::Thread* thread, sead::MessageQueue::Element msg);
    bool c(s32 file_idx, s32 directory_num, s32 something);
    bool writeSaveFile(const sead::SafeString& path_prefix, const sead::SafeString& path,
                       s32 directory_num, bool flag);

    /// Serialises a savedata file flag into the save buffer, taking the value to store from the
    /// matching trigger parameter flag. Used as the delegate target while iterating a save file.
    void invoked(const res::GameSaveData::Flag& flag);
    /// Looks the given savedata file flag up in the trigger parameter and fills in its type and
    /// index. Used as the delegate target by `loadFlagValuesFromTriggerParam`.
    void invokedLoadFlagValueFromTriggerParam(res::GameSaveData::Flag& flag);

    /// Loads the save file with the given index into `mHandle2`.
    bool loadSaveFile(u32 file_idx);
    void loadSavedataformat(const sead::SafeString& path, sead::Heap* heap);
    void unloadResources();

    /// Save manager states used by the save/load sequences. Names are guesses.
    void __auto1(s32 save_slot, const sead::SafeString& path);
    void __auto2(bool x, const sead::SafeString& path);
    void __auto4();
    void __auto5();
    void __auto6(s32 save_slot);

    // Flag serialisation helpers for each supported flag type, dispatched by `invoked`.
    bool saveBoolFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveS32Flag(const res::GameSaveData::Flag& flag, FlagS32* trig, s32 size, bool x);
    bool saveF32Flag(const res::GameSaveData::Flag& flag, FlagF32* trig, s32 size, bool x);
    bool saveStrFlag(const res::GameSaveData::Flag& flag, FlagString* trig, s32 size, bool x);
    bool saveStr64Flag(const res::GameSaveData::Flag& flag, FlagString64* trig, s32 size, bool x);
    bool saveStr256Flag(const res::GameSaveData::Flag& flag, FlagString256* trig, s32 size, bool x);
    bool saveVec2fFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveVec3fFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveVec4fFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveBoolArrayFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveS32ArrayFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveF32ArrayFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveStrArrayFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveStr64ArrayFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveStr256ArrayFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveVec2fArrayFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveVec3fArrayFlag(const res::GameSaveData::Flag& flag, TriggerParam* param);
    bool saveVec4fArrayFlag(const res::GameSaveData::Flag& flag, TriggerParam* param,
                            u32 name_hash);

    sead::Heap* mHeap = nullptr;                 // 0x28
    sead::DelegateThread* mThread = nullptr;     // 0x30
    s32 mMode = 0;                               // 0x38
    u32 mSaveState = 0;                          // 0x3c
    u32 mLoadAttempts = 0;                       // 0x40
    sead::FixedSafeString<32> mSavePathAct;      // 0x48
    sead::FixedSafeString<32> mSavePath;         // 0x80
    u8 mSomeFlag = 0;                            // 0xb8
    sead::FixedSafeString<32> mSavePathCommon;   // 0xc0
    bool _f8 = false;                            // 0xf8
    u8* _100 = nullptr;                          // 0x100
    sead::FixedSafeString<32> mSavePathExtra;    // 0x108
    u32 _140 = 0;                                // 0x140
    u32 _144 = 0;                                // 0x144
    s32 mSaveNumbers[33]{};                      // 0x148
    sead::FixedSafeString<256> mFilePath;        // 0x1d0
    sead::FileHandle mFileHandle;                // 0x2e8
    res::Handle mHandle;                         // 0x328
    sead::SafeArray<res::Handle, 32> mHandles;   // 0x378
    res::ArchiveFileDevice mArchiveFileDevice;   // 0xd78
    res::GameSaveData* mGameSaveData = nullptr;  // 0xe00
    u8* mSaveDataBuffer = nullptr;               // 0xe08
    u32 mSaveDataBufferCapacity = 0;             // 0xe10
    u32 mSaveDataWriteOffset = 0;                // 0xe14
    u32 mSaveDataReadOffset = 0;                 // 0xe18
    u32 _e1c = 0;                                // 0xe1c
    u8* mWorkBuffer = nullptr;                   // 0xe20
    u32 mPictureSize = 0;                        // 0xe28
    bool mPictureDirty = false;                  // 0xe2c
    u8* mPictureBuffer = nullptr;                // 0xe30
    u32 mPictureBufferCapacity = 0;              // 0xe38
    u32 _e3c = 0;                                // 0xe3c
    u32 mSaveFileIndex = 0;                      // 0xe40
    u32 _e44 = 0;                                // 0xe44
    u8 _e48[0x18]{};                             // 0xe48
    sead::FixedSafeString<256> mWorkPath;        // 0xe60
    u32 mNumTrackBlocks = 0;                     // 0xf78
    u32 _f7c = 0;                                // 0xf7c
    u8* mDemoBuffer = nullptr;                   // 0xf80
    u32 _f88 = 0;                                // 0xf88
    bool _f8c = false;                           // 0xf8c
    u8 _f8d[3]{};                                // 0xf8d
    u32 _f90 = 0;                                // 0xf90
    /// The type of file that is currently loaded; set to 2 while option.sav is being loaded.
    u32 mLoadFileType = 0;           // 0xf94
    TriggerParam* mParam = nullptr;  // 0xf98

    /// Signals used by the save system to run its callbacks at the relevant points of the
    /// save/load sequence. Names are guesses.
    sead::DelegateEvent<Manager::ResetEvent*> mBeforeSaveSignal;  // 0xfa0
    sead::DelegateEvent<Manager::ResetEvent*> mAfterSaveSignal;   // 0xfc0
    sead::DelegateEvent<Manager::ResetEvent*> mBeforeLoadSignal;  // 0xfe0
    sead::DelegateEvent<Manager::ResetEvent*> mAfterLoadSignal;   // 0x1000

    /// Delegates that SaveSystem registers so the save manager can query it.
    sead::IDelegate2R<bool, bool, bool>* mRequestAutoSaveDelegate = nullptr;  // 0x1020
    sead::IDelegate1<f32>* mStartAutoSaveTimerDelegate = nullptr;             // 0x1028
    sead::IDelegateR<bool>* mIsBusyDelegate = nullptr;                        // 0x1030
    u32 mCaptionPictSizeFlagHash = 0;                                         // 0x1038
    u32 _103c = 0;                                                            // 0x103c
    sead::SafeString mEmptyString;                                            // 0x1040
    u8* _1050 = nullptr;                                                      // 0x1050
    sead::BitFlag8 mFlags;                                                    // 0x1058
    u8 _1059 = 0;                                                             // 0x1059
    bool _105a = false;                                                       // 0x105a
    bool mIsDemo = false;                                                     // 0x105b
    u8 _105c[4]{};                                                            // 0x105c
    res::Handle mHandle2;                                                     // 0x1060
    sead::FixedSafeString<256> mStr;                                          // 0x10b0

    struct SaveBlock {
        s32 file_index;
        s32 offset;
        s32 size;
    };
    KSYS_CHECK_SIZE_NX150(SaveBlock, 0xc);

    sead::FixedObjArray<SaveBlock, 128> mSaveBlocks;  // 0x11c8
};
KSYS_CHECK_SIZE_NX150(SaveMgr, 0x1de8);

}  // namespace gdt
}  // namespace ksys
