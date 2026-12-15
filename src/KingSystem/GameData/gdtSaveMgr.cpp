#include "KingSystem/GameData/gdtSaveMgr.h"

#include <codec/seadHashCRC32.h>
#include <filedevice/nin/seadNinSaveFileDeviceNin.h>
#include <filedevice/seadFileDeviceMgr.h>
#include <nn/account.h>
#include <nn/fs/fs_Save.h>
#include <prim/seadDelegate.h>
#include <prim/seadMemUtil.h>
#include <thread/seadDelegateThread.h>
#include <thread/seadMessageQueue.h>
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/GameData/gdtTriggerParam.h"
#include "KingSystem/Resource/resEntryFactory.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resResourceArchive.h"
#include "KingSystem/Resource/resResourceGameSaveData.h"
#include "KingSystem/Resource/resSystem.h"
#include "KingSystem/System/Account.h"
#include "KingSystem/Utils/HeapUtil.h"

namespace ksys::gdt {

SEAD_SINGLETON_DISPOSER_IMPL(SaveMgr)

// NON_MATCHING: clang schedules and merges the stores that initialise the members in a
// different order (for example adjacent constant byte stores are combined); the same members are
// initialised with the same values.
SaveMgr::SaveMgr()
    : mMode(3), mSaveState(4), _40(4), _f8(true), _144(30), mArchiveFileDevice(nullptr),
      mNumTrackBlocks(4), _f88(0xffffffff), _103c(0xffffffff), _1059(0xff) {}

// NON_MATCHING: clang allocates registers and lays out the duplicated signal cleanup loops with a
// different stack frame; the destroyed members and their destruction order are identical.
SaveMgr::~SaveMgr() {
    if (mDemoBuffer) {
        delete[] mDemoBuffer;
        mDemoBuffer = nullptr;
    }

    if (mHeap) {
        mHeap->destroy();
        mHeap = nullptr;
        mSaveDataBuffer = nullptr;
        mPictureBuffer = nullptr;
    }

    mThread = nullptr;
    mMode = 3;
    mSaveState = 4;
    _40 = 4;
}

// NON_MATCHING: clang allocates registers and lays out the branches that choose the save buffer
// heap differently, and keeps mIsDemo cached differently; the same allocations, values and calls
// are performed.
void SaveMgr::init(const InitArg& arg) {
    mIsDemo = arg.is_demo;
    mHeap = util::DualHeap::create(arg.heap_size, "SaveMgr", arg.heap, arg.heap2, 8,
                                   sead::Heap::cHeapDirection_Forward, false);

    const s32 extra_buffer_size = arg.extra_buffer_size;
    sead::Heap* const debug_heap = util::getDebugHeap2();
    const bool use_extra_buffer = debug_heap != nullptr && extra_buffer_size != 0;

    sead::Heap* buffer_heap;
    if (use_extra_buffer) {
        mHeap->tryAlloc(arg.buf_size, arg.buf_alignment);
        mSaveDataBufferCapacity = arg.buf_size + extra_buffer_size;
        buffer_heap = debug_heap;
    } else {
        mSaveDataBufferCapacity = arg.buf_size;
        buffer_heap = mHeap;
    }

    mSaveDataBuffer = new (buffer_heap, arg.buf_alignment) u8[mSaveDataBufferCapacity];
    sead::MemUtil::fillZero(mSaveDataBuffer, mSaveDataBufferCapacity);

    mWorkBuffer = new (mHeap, 8) u8[0x100];

    mPictureBuffer = new (mHeap, arg.buf_alignment) u8[arg.size2];
    sead::MemUtil::fillZero(mPictureBuffer, arg.size2);
    mPictureBufferCapacity = arg.size2;

    mThread = new (mHeap, 8) sead::DelegateThread(
        "SaveMgrThread",
        new (mHeap, 8) sead::Delegate2<SaveMgr, sead::Thread*, sead::MessageQueue::Element>(
            this, &SaveMgr::SaveMgrThread),
        mHeap, arg.thread_priority, sead::MessageQueue::BlockType::Blocking, 0x7fffffff,
        arg.thread_stack_size, 0x20);

    mThread->setAffinity(arg.thread_affinity);
    mThread->start();

    mountSaveData(arg);
    mMode = 0;

    if (arg.is_demo) {
        _105a = arg.save_rid_demo_dir.isEmpty();
        if (use_extra_buffer) {
            mHeap->tryAlloc(arg.buf_size, arg.buf_alignment);
            mDemoBuffer = new (debug_heap, arg.buf_alignment) u8[mSaveDataBufferCapacity];
        } else {
            mDemoBuffer = new (mHeap, arg.buf_alignment) u8[mSaveDataBufferCapacity];
        }
        sead::MemUtil::fillZero(mDemoBuffer, mSaveDataBufferCapacity);
    } else {
        _105a = false;
    }

    _f8 = true;
}

namespace {

sead::FixedSafeString<16> sGameDataDir{"GameData/"};
sead::FixedSafeString<16> sSaveDataFormatResName{"bgsvdata"};
sead::FixedSafeString<16> sSaveDataFormatExt{"sarc"};

}  // namespace

// NON_MATCHING: clang reloads the save info directory number after building the path instead of
// keeping it in a register during the files lookup; the logic and values are identical.
bool SaveMgr::c(s32 file_idx, s32 directory_num, s32 something) {
    res::GameSaveData::SaveInfo* save_info = mGameSaveData->getSaveInfo();
    if (!save_info)
        return false;

    const sead::PtrArray<res::GameSaveData::File>& files = mGameSaveData->getFiles();
    res::GameSaveData::File* file =
        static_cast<u32>(file_idx) < static_cast<u32>(files.size()) ? files[file_idx] : nullptr;

    sead::FormatFixedSafeString<256> path("%s", file->info->name.cstr());
    if (save_info->directory_num >= 2 && !file->info->is_common_at_same_account)
        path.format("%d/%s", mSaveNumbers[0], file->info->name.cstr());

    sead::SafeString prefix = mSavePath;
    mSomeFlag = 0;
    if (directory_num == 0 && !mEmptyString.isEmpty()) {
        prefix = mEmptyString;
        mSomeFlag |= 4;
    } else if (file->info->is_common) {
        prefix = mSavePathAct;
        mSomeFlag |= 1;
    } else {
        mSomeFlag |= 2;
    }

    mFilePath.copy(path);
    return writeSaveFile(prefix, path, directory_num, (something & 1) != 0);
}

bool SaveMgr::enableGdtMgrChangeOnlyMode(s32 save_number) {
    if (mMode != 0)
        return false;

    mMode = 1;
    mSaveNumbers[0] = save_number;

    gdt::Manager* mgr = gdt::Manager::instance();
    if (!mgr)
        return false;

    mgr->setChangeOnlyMode();
    mThread->sendMessage(1, sead::MessageQueue::BlockType::NonBlocking);
    return true;
}

// NON_MATCHING: clang hoists the size comparison above the mode check and materializes the
// early-return path in an extra block; the logic is otherwise identical.
bool SaveMgr::saveAlbumPicture(const sead::SafeString& name, const u8* data, s32 data_size,
                               s32 buffer_size) {
    if (data_size == 0)
        return false;
    if (mMode != 0)
        return false;
    if (data_size > buffer_size)
        return false;
    if (mSaveDataBufferCapacity <= static_cast<u32>(buffer_size))
        return false;

    mMode = 2;
    mPictureDirty = true;
    sead::MemUtil::fillZero(mPictureBuffer, buffer_size);
    sead::MemUtil::copy(mPictureBuffer, data, data_size);
    mPictureSize = buffer_size;

    mFilePath.copy(name);

    mThread->sendMessage(3, sead::MessageQueue::BlockType::NonBlocking);
    return true;
}

// NON_MATCHING: clang hoists the size comparison above the mode check and materializes the
// early-return path in an extra block; the logic is otherwise identical.
bool SaveMgr::saveJpegToFile(const sead::SafeString& name, const u8* data, s32 data_size,
                             s32 buffer_size) {
    if (data_size == 0)
        return false;
    if (mMode != 0)
        return false;
    if (data_size > buffer_size)
        return false;
    if (mSaveDataBufferCapacity <= static_cast<u32>(buffer_size))
        return false;

    mMode = 2;
    mPictureDirty = true;
    sead::MemUtil::fillZero(mPictureBuffer, buffer_size);
    sead::MemUtil::copy(mPictureBuffer, data, data_size);
    mPictureSize = buffer_size;

    mFilePath.copy(name);

    mThread->sendMessage(3, sead::MessageQueue::BlockType::NonBlocking);
    return true;
}

bool SaveMgr::someCheck() {
    return mSaveFileIndex >= static_cast<u32>(mGameSaveData->getFiles().size());
}

// NON_MATCHING: clang assigns the stack slots of the two temporary path strings and the load
// request in a different order than the original, so every stack offset differs; the logic is
// otherwise identical.
bool SaveMgr::loadSaveFile(u32 file_idx) {
    res::GameSaveData::SaveInfo* save_info = mGameSaveData->getSaveInfo();
    if (!save_info)
        return false;

    const s32 directory_num = save_info->directory_num;

    const sead::PtrArray<res::GameSaveData::File>& files = mGameSaveData->getFiles();
    res::GameSaveData::File* file =
        file_idx < static_cast<u32>(files.size()) ? files[file_idx] : nullptr;

    sead::FormatFixedSafeString<256> path("%s", file->info->name.cstr());
    if (directory_num >= 2 && !file->info->is_common_at_same_account)
        path.format("%d/%s", mSaveNumbers[0], file->info->name.cstr());

    sead::FormatFixedSafeString<256> full_path("%s/%s", mStr.cstr(), path.cstr());

    res::LoadRequest request;
    request.mRequester = "ukingSaveMgr";
    request.mPath = full_path;
    request.mIsOnDemandLoad = true;
    request.mDeferUnload = false;
    request.mAocFileDevice = nullptr;

    return mHandle2.load(full_path, &request, nullptr) != nullptr;
}

// NON_MATCHING: identical logic and calls, but clang assigns different stack slots and registers
// to the directory entry, the loaded file names and the load requests and orders the blocks
// differently (it e.g. zeroes the resource list before copying the directory entry name instead of
// after), so the compiled function is about 4% smaller than the original.
void SaveMgr::loadSavedataformat(const sead::SafeString& path, sead::Heap* heap) {
    res::LoadRequest request;
    request.mRequester = "SaveMgr";
    request.mDeferUnload = false;

    auto* archive = sead::DynamicCast<res::Archive>(mHandle.load(path, &request, nullptr));
    if (!archive)
        return;

    mArchiveFileDevice.setArchive(archive);

    sead::DirectoryHandle dir;
    mArchiveFileDevice.tryOpenDirectory(&dir, "");
    if (!dir.getDevice())
        return;

    res::GameSaveData* resources[32] = {};
    sead::DirectoryEntry entry;
    sead::FixedSafeString<256> file_names[32];
    s32 num_files = 0;

    while (num_files < 32) {
        if (!dir.read(&entry, 1))
            break;
        if (entry.is_directory)
            continue;

        res::LoadRequest file_request;
        file_request.mRequester = "SaveMgr";
        file_request.mUseInstanceHeap = true;
        file_request.mDeferUnload = false;
        file_request.mAocFileDevice = &mArchiveFileDevice;

        res::GameSaveData* resource = sead::DynamicCast<res::GameSaveData>(
            mHandles[num_files].load(entry.name, &file_request, nullptr));
        if (resource) {
            file_names[num_files] = entry.name;
            resources[num_files] = resource;

            // Keep the files in name order so that merging them does not depend on the order in
            // which the directory entries happen to be read.
            for (s32 j = 0; j < num_files; ++j) {
                if (file_names[j] > entry.name) {
                    for (s32 k = num_files; k > j; --k) {
                        file_names[k] = file_names[k - 1];
                        resources[k] = resources[k - 1];
                    }
                    file_names[j] = entry.name;
                    resources[j] = resource;
                    break;
                }
            }
        }

        ++num_files;
    }

    mGameSaveData = new (heap) res::GameSaveData;
    if (!mGameSaveData)
        return;

    sead::SafeArray<u32, 32> hashes{};
    sead::SafeArray<s32, 32> counts{};
    s32 num_unique = 0;

    // Several resources may describe the same save file: merge their flag counts, keeping the
    // order in which the files were first seen.
    for (s32 i = 0; i < num_files; ++i) {
        res::GameSaveData::File* file = resources[i]->getFiles()[0];
        const s32 count = file->flags.size();
        const u32 hash = sead::HashCRC32::calcStringHash(file->info->name);

        for (s32 j = 0; j < 32; ++j) {
            if (hashes[j] == 0) {
                hashes[j] = hash;
                counts[j] = count;
                ++num_unique;
                break;
            }

            if (hashes[j] == hash) {
                counts[j] += count;
                break;
            }
        }
    }

    mGameSaveData->allocFiles(num_unique, heap);
    for (s32 i = 0; i < num_unique; ++i) {
        mGameSaveData->addFile(hashes[i], heap);
        mGameSaveData->allocFlags(hashes[i], counts[i], heap);
    }

    for (s32 i = 0; i < num_files; ++i)
        mGameSaveData->copyFrom(*resources[i], heap);

    mGameSaveData->sortFlags();
}

void SaveMgr::unloadResources() {
    for (s32 i = 0; i < mHandles.size(); ++i)
        mHandles[i].requestUnload();

    mHandle.requestUnload();
}

void SaveMgr::registerGameSavedataFactoryAndLoad() {
    auto* factory = new (mHeap) res::EntryFactory<res::GameSaveData>(1.0, 0x300000);
    res::registerEntryFactory(factory, sSaveDataFormatResName);

    sead::FixedSafeString<1024> path;
    path.format("%s%s.%s", sGameDataDir.cstr(), "savedataformat", sSaveDataFormatExt.cstr());

    loadSavedataformat(path, mHeap);

    sead::MemUtil::fill(mSaveNumbers + 1, 0xff, 0x80);

    unloadResources();
    mHeap->adjust();
}

// NON_MATCHING: clang merges the two early-out checks into a conditional compare and does not
// emit sibling calls for the (not yet decompiled) flag serialisation helpers, so the dispatch
// cases share a common epilogue and the frame is laid out differently; the logic is identical.
void SaveMgr::invoked(const res::GameSaveData::Flag& flag) {
    if (mSaveState == 3)
        return;
    if (!Manager::instance())
        return;

    TriggerParam* param = mParam;
    if (!param)
        return;

    const u32 name_hash = flag.kv.name_hash;
    const s32 type = flag.type;
    switch (type) {
    case FlagType::Bool:
        saveBoolFlag(flag, param);
        return;

    case FlagType::S32: {
        const s32 idx = flag.kv.value;
        if (idx >= param->mS32Flags.size())
            return;
        if (idx < 0)
            return;
        FlagS32* trig = param->getS32Flag(idx);
        if (!trig)
            return;
        if (saveS32Flag(flag, trig, 4, false)) {
            if (mSaveState == 4)
                mSaveState = 0;
        } else {
            mSaveState = 3;
        }
        return;
    }

    case FlagType::F32: {
        const s32 idx = flag.kv.value;
        if (idx >= param->mF32Flags.size())
            return;
        if (idx < 0)
            return;
        FlagF32* trig = param->getF32Flag(idx);
        if (!trig)
            return;
        if (saveF32Flag(flag, trig, 4, false)) {
            if (mSaveState == 4)
                mSaveState = 0;
        } else {
            mSaveState = 3;
        }
        return;
    }

    case FlagType::String: {
        const s32 idx = flag.kv.value;
        if (idx >= param->mStringFlags.size())
            return;
        if (idx < 0)
            return;
        FlagString* trig = param->getStrFlag(idx);
        if (!trig)
            return;
        if (saveStrFlag(flag, trig, 0x20, false)) {
            if (mSaveState == 4)
                mSaveState = 0;
        } else {
            mSaveState = 3;
        }
        return;
    }

    case FlagType::String64: {
        const s32 idx = flag.kv.value;
        if (idx >= param->mString64Flags.size())
            return;
        if (idx < 0)
            return;
        FlagString64* trig = param->getStr64Flag(idx);
        if (!trig)
            return;
        if (saveStr64Flag(flag, trig, 0x40, false)) {
            if (mSaveState == 4)
                mSaveState = 0;
        } else {
            mSaveState = 3;
        }
        return;
    }

    case FlagType::String256: {
        const s32 idx = flag.kv.value;
        if (idx >= param->mString256Flags.size())
            return;
        if (idx < 0)
            return;
        FlagString256* trig = param->getStr256Flag(idx);
        if (!trig)
            return;
        if (saveStr256Flag(flag, trig, 0x100, false)) {
            if (mSaveState == 4)
                mSaveState = 0;
        } else {
            mSaveState = 3;
        }
        return;
    }

    case FlagType::Vector2f:
        saveVec2fFlag(flag, param);
        return;
    case FlagType::Vector3f:
        saveVec3fFlag(flag, param);
        return;
    case FlagType::Vector4f:
        saveVec4fFlag(flag, param);
        return;
    case FlagType::BoolArray:
        saveBoolArrayFlag(flag, param);
        return;
    case FlagType::S32Array:
        saveS32ArrayFlag(flag, param);
        return;
    case FlagType::F32Array:
        saveF32ArrayFlag(flag, param);
        return;
    case FlagType::StringArray:
        saveStrArrayFlag(flag, param);
        return;
    case FlagType::String64Array:
        saveStr64ArrayFlag(flag, param);
        return;
    case FlagType::String256Array:
        saveStr256ArrayFlag(flag, param);
        return;
    case FlagType::Vector2fArray:
        saveVec2fArrayFlag(flag, param);
        return;
    case FlagType::Vector3fArray:
        saveVec3fArrayFlag(flag, param);
        return;
    case FlagType::Vector4fArray:
        saveVec4fArrayFlag(flag, param, name_hash);
        return;

    default:
        return;
    }
}

void SaveMgr::invokedLoadFlagValueFromTriggerParam(res::GameSaveData::Flag& flag) {
    if (!Manager::instance())
        return;

    TriggerParam* param = mParam;
    if (!param)
        return;

    const u32 name_hash = flag.kv.name_hash;

    {
        s32 idx = 0;
        flag.kv.value = -1;
        flag.buffer_offset = 0;
        if (param->getBoolFlagAndIdx(&idx, name_hash)) {
            flag.type = FlagType::Bool;
            flag.kv.value = idx;
            return;
        }
    }
    {
        s32 idx = 0;
        flag.kv.value = -1;
        flag.buffer_offset = 0;
        if (param->getS32FlagAndIdx(&idx, name_hash)) {
            flag.type = FlagType::S32;
            flag.kv.value = idx;
            return;
        }
    }
    {
        s32 idx = 0;
        flag.kv.value = -1;
        flag.buffer_offset = 0;
        if (param->getF32FlagAndIdx(&idx, name_hash)) {
            flag.type = FlagType::F32;
            flag.kv.value = idx;
            return;
        }
    }
    {
        s32 idx = 0;
        flag.kv.value = -1;
        flag.buffer_offset = 0;
        if (param->getStrFlagAndIdx(&idx, name_hash)) {
            flag.type = FlagType::String;
            flag.kv.value = idx;
            return;
        }
    }
    {
        s32 idx = 0;
        flag.kv.value = -1;
        flag.buffer_offset = 0;
        if (param->getStr64FlagAndIdx(&idx, name_hash)) {
            flag.type = FlagType::String64;
            flag.kv.value = idx;
            return;
        }
    }
    {
        s32 idx = 0;
        flag.kv.value = -1;
        flag.buffer_offset = 0;
        if (param->getStr256FlagAndIdx(&idx, name_hash)) {
            flag.type = FlagType::String256;
            flag.kv.value = idx;
            return;
        }
    }
    {
        s32 idx = 0;
        flag.kv.value = -1;
        flag.buffer_offset = 0;
        if (param->getVec2fFlagAndIdx(&idx, name_hash)) {
            flag.type = FlagType::Vector2f;
            flag.kv.value = idx;
            return;
        }
    }
    {
        s32 idx = 0;
        flag.kv.value = -1;
        flag.buffer_offset = 0;
        if (param->getVec3fFlagAndIdx(&idx, name_hash)) {
            flag.type = FlagType::Vector3f;
            flag.kv.value = idx;
            return;
        }
    }
    {
        s32 idx = 0;
        flag.kv.value = -1;
        flag.buffer_offset = 0;
        if (param->getVec4fFlagAndIdx(&idx, name_hash)) {
            flag.type = FlagType::Vector4f;
            flag.kv.value = idx;
            return;
        }
    }

    {
        s32 size = 0;
        if (param->getBoolArraySizeByHash(&size, name_hash)) {
            s32 idx = 0;
            flag.kv.value = -1;
            flag.buffer_offset = 0;
            if (param->getBoolFlagAndIdx(&idx, name_hash, 0)) {
                flag.type = FlagType::BoolArray;
                flag.kv.value = idx;
                return;
            }
        }
    }
    {
        s32 size = 0;
        if (param->getS32ArraySizeByHash(&size, name_hash)) {
            s32 idx = 0;
            flag.kv.value = -1;
            flag.buffer_offset = 0;
            if (param->getS32FlagAndIdx(&idx, name_hash, 0)) {
                flag.type = FlagType::S32Array;
                flag.kv.value = idx;
                return;
            }
        }
    }
    {
        s32 size = 0;
        if (param->getF32ArraySizeByHash(&size, name_hash)) {
            s32 idx = 0;
            flag.kv.value = -1;
            flag.buffer_offset = 0;
            if (param->getF32FlagAndIdx(&idx, name_hash, 0)) {
                flag.type = FlagType::F32Array;
                flag.kv.value = idx;
                return;
            }
        }
    }
    {
        s32 size = 0;
        if (param->getStrArraySizeByHash(&size, name_hash)) {
            s32 idx = 0;
            flag.kv.value = -1;
            flag.buffer_offset = 0;
            if (param->getStrFlagAndIdx(&idx, name_hash, 0)) {
                flag.type = FlagType::StringArray;
                flag.kv.value = idx;
                return;
            }
        }
    }
    {
        s32 size = 0;
        if (param->getStr64ArraySizeByHash(&size, name_hash)) {
            s32 idx = 0;
            flag.kv.value = -1;
            flag.buffer_offset = 0;
            if (param->getStr64FlagAndIdx(&idx, name_hash, 0)) {
                flag.type = FlagType::String64Array;
                flag.kv.value = idx;
                return;
            }
        }
    }
    {
        s32 size = 0;
        if (param->getStr256ArraySizeByHash(&size, name_hash)) {
            s32 idx = 0;
            flag.kv.value = -1;
            flag.buffer_offset = 0;
            if (param->getStr256FlagAndIdx(&idx, name_hash, 0)) {
                flag.type = FlagType::String256Array;
                flag.kv.value = idx;
                return;
            }
        }
    }
    {
        s32 size = 0;
        if (param->getVec2fArraySizeByHash(&size, name_hash)) {
            s32 idx = 0;
            flag.kv.value = -1;
            flag.buffer_offset = 0;
            if (param->getVec2fFlagAndIdx(&idx, name_hash, 0)) {
                flag.type = FlagType::Vector2fArray;
                flag.kv.value = idx;
                return;
            }
        }
    }
    {
        s32 size = 0;
        if (param->getVec3fArraySizeByHash(&size, name_hash)) {
            s32 idx = 0;
            flag.kv.value = -1;
            flag.buffer_offset = 0;
            if (param->getVec3fFlagAndIdx(&idx, name_hash, 0)) {
                flag.type = FlagType::Vector3fArray;
                flag.kv.value = idx;
                return;
            }
        }
    }
    {
        s32 size = 0;
        if (param->getVec4fArraySizeByHash(&size, name_hash)) {
            s32 idx = 0;
            flag.kv.value = -1;
            flag.buffer_offset = 0;
            if (param->getVec4fFlagAndIdx(&idx, name_hash, 0)) {
                flag.type = FlagType::Vector4fArray;
                flag.kv.value = idx;
                return;
            }
        }
    }
}

void SaveMgr::loadFlagValuesFromTriggerParam(TriggerParam* param) {
    mParam = param;
    const s32 num_files = mGameSaveData->getFiles().size();
    for (s32 i = 0; i < num_files; ++i)
        mGameSaveData->getFiles()[i]->forEachFlag(
            {this, &SaveMgr::invokedLoadFlagValueFromTriggerParam});
    mParam = nullptr;
}

}  // namespace ksys::gdt
