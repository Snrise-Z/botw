#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <filedevice/seadFileDevice.h>
#include <heap/seadDisposer.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadMessageQueue.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class DelegateThread;
class Thread;
}  // namespace sead

namespace ksys {

namespace res {
class GameSaveData;
}

namespace util {
class DualHeap;
}

namespace gdt {
class FlagBase;
}

class SaveMgr {
    SEAD_SINGLETON_DISPOSER(SaveMgr)
    SaveMgr();
    virtual ~SaveMgr();

public:
    struct InitArg {
        sead::Heap* heap;
        u32 _8;
        u32 buf_size;
        u32 buf_alignment;
        u32 size2;
        u32 thread_priority;
        u32 _1c;
        sead::CoreIdMask thread_affinity;
        sead::SafeString save_common_str = "save_common";
        sead::SafeString save_act_str = "save_act";
        bool is_demo = false;
        sead::SafeString save_rid_demo_dir;
        sead::Heap* _60 = nullptr;
        u32 _68 = 0;
        u32 _6c;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x70);

    void init(const InitArg& arg);
    void mountSaveData(const InitArg& arg);
    void loadGameSaveData();

    /// Returns whether a save data file is currently loaded.
    bool someCheck();
    /// Re-saves the value of the given flag to the save data file.
    void someCheck_0(gdt::FlagBase* flag);
    /// Saves the value of the given S32 flag to the save data file.
    void someStuff(gdt::FlagBase* flag);
    /// Refreshes all flag categories from the save data file.
    void x_7();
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

private:
    void SaveMgrThread(sead::Thread* thread, sead::MessageQueue::Element msg);
    bool c(s32 file_idx, s32 directory_num, s32 something);

    sead::Heap* mHeap = nullptr;                 // 0x28
    sead::DelegateThread* mThread = nullptr;     // 0x30
    s32 mMode = 0;                               // 0x38
    u32 _3c = 0;                                 // 0x3c
    u32 _40 = 0;                                 // 0x40
    sead::FixedSafeString<32> mSavePathAct;      // 0x48
    sead::FixedSafeString<32> mSavePath;         // 0x80
    bool mSomeFlag = false;                      // 0xb8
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
    sead::ArchiveFileDevice mArchiveFileDevice;  // 0xd78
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
    u8 _e40[0x20]{};                             // 0xe40
    sead::FixedSafeString<256> mWorkPath;        // 0xe60
    u32 _f78 = 0;                                // 0xf78
    u32 _f7c = 0;                                // 0xf7c
    u8* mDemoBuffer = nullptr;                   // 0xf80
    u32 _f88 = 0;                                // 0xf88
    bool _f8c = false;                           // 0xf8c
    u8 _f8d[3]{};                                // 0xf8d
    u8* _f90 = nullptr;                          // 0xf90
    void* _f98 = nullptr;                        // 0xf98
    u8 _fa0[0x80]{};                             // 0xfa0
    u8* _1020 = nullptr;                         // 0x1020
    u8* _1028 = nullptr;                         // 0x1028
    u8* _1030 = nullptr;                         // 0x1030
    u32 _1038 = 0;                               // 0x1038
    u32 _103c = 0;                               // 0x103c
    sead::SafeString mEmptyString;               // 0x1040
    u8* _1050 = nullptr;                         // 0x1050
    bool _1058 = false;                          // 0x1058
    u8 _1059 = 0;                                // 0x1059
    bool _105a = false;                          // 0x105a
    bool mIsDemo = false;                        // 0x105b
    u8 _105c[4]{};                               // 0x105c
    res::Handle mHandle2;                        // 0x1060
    sead::FixedSafeString<256> mStr;             // 0x10b0
    u8 _11c8[0x10]{};                            // 0x11c8
    u8 _11d8[0x10]{};                            // 0x11d8
    u8 _11e8[0x800]{};                           // 0x11e8
    u8 _19e8[0x400]{};                           // 0x19e8
};
KSYS_CHECK_SIZE_NX150(SaveMgr, 0x1de8);

}  // namespace ksys
