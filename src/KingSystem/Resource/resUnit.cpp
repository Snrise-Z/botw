#include "KingSystem/Resource/resUnit.h"
#include <filedevice/seadArchiveFileDevice.h>
#include <filedevice/seadFileDeviceMgr.h>
#include <filedevice/seadPath.h>
#include <heap/seadHeapMgr.h>
#include <resource/seadArchiveRes.h>
#include <resource/seadResource.h>
#include <resource/seadResourceMgr.h>
#include <resource/seadSZSDecompressor.h>
#include <thread/seadThread.h>
#include <time/seadTickSpan.h>
#include "KingSystem/Resource/resArchiveFileDevice.h"
#include "KingSystem/Resource/resCache.h"
#include "KingSystem/Resource/resCacheCriticalSection.h"
#include "KingSystem/Resource/resControlTask.h"
#include "KingSystem/Resource/resEntryFactory.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resOffsetReadFileDevice.h"
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/Resource/resResourceMgrTask.h"
#include "KingSystem/Resource/resSystem.h"
#include "KingSystem/Resource/resUnitCallback.h"
#include "KingSystem/System/OverlayArena.h"
#include "KingSystem/Utils/Debug.h"

namespace ksys::res {

ResourceUnit::ResourceUnit(const InitArg& arg)
    : mArena(arg.arena), mLoadReqArena(arg.load_req->mArena), mLoadReqField68(arg.load_req->_68),
      mCache(arg.cache), mFileDevice(arg.load_req->mFileDevice),
      mLoadReqAllocSize(arg.load_req->_34), mAllocSize(arg.alloc_size), mPath(arg.path),
      mHeap(arg.heap) {
    init(arg);
}

ResourceUnit::ResourceUnit() = default;

bool ResourceUnit::init(const ResourceUnit::InitArg& arg) {
    mCacheFlags.makeAllZero();
    mFlags.makeAllZero();
    mStatusFlags.makeAllZero();
    mStatus = Status::_0;
    mArena = arg.arena;
    mArena1 = nullptr;
    mArena2 = nullptr;
    mLoadReqArena = arg.load_req->mArena;
    mArchiveRes = nullptr;
    mResource = nullptr;
    mLoadReqField68 = arg.load_req->_68;
    mCache = arg.cache;
    mFileDevice = arg.load_req->mFileDevice;
    mLoadReqAllocSize = arg.load_req->_34;
    mAllocSize = arg.alloc_size;
    mInfoAllocSize = 0;
    mRefCount.storeNonAtomic(0);
    mCounter.storeNonAtomic(0);
    mEvent.resetSignal();
    mLoadArg = {};
    mPath = arg.path;
    mHeap = arg.heap;

    if (arg.load_req->mPackHandle) {
        SimplePackedLoadRequest request;
        request._8 = true;
        request.mRequester = "ResourceUnit";
        request.mLaneId = 2;
        request.mPack = arg.load_req->mPackHandle;
        mArchiveRes = sead::DynamicCast<sead::ArchiveRes>(mArchiveResHandle.load("", &request));
    }

    mMapNode.key().setKey(mPath);

    mLoadArg.path = mPath;
    mLoadArg.instance_heap = nullptr;
    mLoadArg.instance_alignment = sizeof(void*);
    mLoadArg.load_data_heap = nullptr;
    mLoadArg.load_data_alignment = arg.load_req->mLoadDataAlignment;
    mLoadArg.load_data_buffer = nullptr;
    mLoadArg.load_data_buffer_size = arg.load_req->mBufferSize;
    mLoadArg.factory = arg.load_req->mEntryFactory;
    mLoadArg.device = arg.load_req->mAocFileDevice;
    mLoadArg.assert_on_alloc_fail = false;

    bool load_from_archive;
    if (sead::IsDerivedFrom<sead::ArchiveFileDevice>(mLoadArg.device))
        load_from_archive = true;
    else
        load_from_archive = arg.load_req->mPackHandle != nullptr;

    mStatusFlags.change(StatusFlag::BufferSizeIsNonZero, arg.load_req->mBufferSize != 0);
    mStatusFlags.change(StatusFlag::LoadFromArchive, load_from_archive);
    mStatusFlags.change(StatusFlag::LoadReqField24IsTrue, arg.load_req->_24);

    mFlags.change(Flag::_1, arg.set_flag_1);
    mFlags.change(Flag::_2, arg.set_flag_2);
    mFlags.change(Flag::_4, arg.set_flag_4);

#ifdef MATCHING_HACK_NX_CLANG
    mStatusFlags.change(StatusFlag::DeferredUnload,
                        arg.defer_unload &&
                            !*static_cast<const volatile bool*>(&arg.load_req_field_28));
#else
    mStatusFlags.change(StatusFlag::DeferredUnload, arg.defer_unload && !arg.load_req_field_28);
#endif
    mStatusFlags.change(StatusFlag::_40000, arg.load_req->_27);
    mStatusFlags.change(StatusFlag::HasHeap, arg.heap != nullptr);
    mStatusFlags.change(StatusFlag::_80000, arg.load_req_field_28);

    if (arg.handle) {
        arg.handle->setUnit(this);
        mRefCount.increment();
        mStatusFlags.reset(StatusFlag::NeedToIncrementRefCount);
    }

    {
        TaskDelegateSetter setter;
        mTask1.setDelegate(setter);
    }

    {
        TaskDelegateSetter setter;
        mTask2.setDelegate(setter);
    }

    if (mStatusFlags.isOn(StatusFlag::_80000)) {
        mRefCount.increment();
        mStatusFlags.reset(StatusFlag::NeedToIncrementRefCount);
        stubbedLogFunction();
    }

    return true;
}

ResourceUnit::~ResourceUnit() {
    unloadArchiveRes();
}

void ResourceUnit::unloadArchiveRes() {
    if (mArchiveRes) {
        mArchiveRes = nullptr;
        mArchiveResHandle.requestUnload();
    }
}

void ResourceUnit::attachHandle(Handle* handle) {
    handle->setUnit(this);
    mRefCount.increment();
    mStatusFlags.reset(StatusFlag::NeedToIncrementRefCount);
}

s32 ResourceUnit::getRefCount() const {
    return mRefCount;
}

ResourceUnit::Status ResourceUnit::getStatus() const {
    return mStatus;
}

static const ResourceUnit::Status sUnitStatusTransitionTable[] = {
    ResourceUnit::Status::_8,  ResourceUnit::Status::_11, ResourceUnit::Status::_11,
    ResourceUnit::Status::_14, ResourceUnit::Status::_14,
};

// NON_MATCHING: ldr + sxtw -> ldrsw
void ResourceUnit::updateStatus() {
    const s32 idx = mStatus;
    if (Status::_2 <= idx && idx <= Status::_6)
        mStatus = sUnitStatusTransitionTable[idx];
}

bool ResourceUnit::isTask1NotQueued() const {
    return mTask1.getStatus() == Task::Status::RemovedFromQueue;
}

bool ResourceUnit::isStatus0() const {
    return mStatus == Status::_0;
}

bool ResourceUnit::isTask1ActiveOrStatus7() const {
    if (!mTask1.isInactive())
        return true;
    if (isTask1NotQueued())
        return false;
    return mStatus == Status::_7;
}

bool ResourceUnit::isStatus1() const {
    return mStatus == Status::_1;
}

bool ResourceUnit::needsParse() const {
    auto* res = sead::DynamicCast<Resource>(mResource);
    if (mStatus != Status::_8 && mStatus != Status::_11)
        return false;
    return res && res->needsParse();
}

bool ResourceUnit::isStatus9_12_15() const {
    return mStatus == Status::_9 || mStatus == Status::_12 || mStatus == Status::_15;
}

// NON_MATCHING: branching for the second if
bool ResourceUnit::isParseOk() const {
    auto* ksys_res = sead::DynamicCast<res::Resource>(mResource);

    const auto status = mStatus.value();

    if (status == Status::_14)
        return true;

    if (status == Status::_8 && !ksys_res)
        return mResource != nullptr;

    if (status == Status::_8 && ksys_res)
        return !ksys_res->needsParse();

    return false;
}

bool ResourceUnit::isStatusFlag8000Set() const {
    return mStatusFlags.isOn(StatusFlag::NeedToIncrementRefCount);
}

bool ResourceUnit::isLinkedToResourceMgr() const {
    return mResMgrUnitListNode.isLinked();
}

size_t ResourceUnit::getHeapSize() const {
    return mHeap ? mHeap->getSize() : 0;
}

sead::Heap* ResourceUnit::getHeap() const {
    return mHeap;
}

bool ResourceUnit::isLinkedToCache() const {
    return mCacheFlags.isOn(CacheFlag::IsLinkedToCache);
}

void ResourceUnit::setIsLinkedToCache(bool linked) {
    mCacheFlags.change(CacheFlag::IsLinkedToCache, linked);
    if (returnFalse())
        stubbedLogFunction();
}

void ResourceUnit::removeFromCache() {
    if (mCache)
        mCache->eraseUnit(this);
    else
        stubbedLogFunction();
}

bool ResourceUnit::removeTask3FromQueue() {
    mTask3.removeFromQueue();
    return true;
}

void ResourceUnit::requestInitLoad(const RequestInitLoadArg& arg) {
    mStatus = Status::_7;

    TaskRequest req;
    req.mHasHandle = arg.has_handle;
    req.mSynchronous = false;
    req.mLaneId = arg.lane_id;
    req.mThread = ResourceMgrTask::instance()->getResourceMemoryThread();
    req.mDelegate = &ResourceMgrTask::instance()->getUnitInitLoadFn().fn;
    req.mUserData = this;
    req.mPostRunCallback = &ResourceMgrTask::instance()->getUnitInitLoadFn().cb;
    req.mName = mPath;
    mTask1.submitRequest(req);

    if (returnFalse2(sead::SafeString(mPath)))
        stubbedLogFunction();
}

bool ResourceUnit::waitForResourceAndParse(Context* context) {
    const auto adjust_heap_and_dec_ref = [&] {
        adjustHeapAndArena();
        if (mStatusFlags.isOn(StatusFlag::_80000)) {
            mRefCount.decrement();
            mStatusFlags.reset(StatusFlag::_80000);
            ksys::res::stubbedLogFunction();
        }
    };

    if (isParseOk())
        return true;

    if (mCounter.increment() >= 1) {
        mEvent.wait();
        if (mStatus != Status::_15 && mStatus != Status::_12)
            return true;
        ksys::res::stubbedLogFunction();
        return false;
    }

    mTask1.wait();
    bool set_status_12 = true;
    if (mResource) {
        auto* res = sead::DynamicCast<ksys::res::Resource>(mResource);
        if (!res || !res->needsParse()) {
            mEvent.setSignal();
            return true;
        }

        bool finish_parsing = mStatus != Status::_8;
        if (!finish_parsing) {
            auto* heap = mHeap;
            mStatus = Status::_10;
            if (context)
                res->setContext(context);

            if (res->parse(context, heap)) {
                mStatus = Status::_11;
                finish_parsing = true;
            } else {
                adjust_heap_and_dec_ref();
            }
        }

        if (finish_parsing) {
            mStatus = Status::_13;
            if (mResource) {
                bool ok = true;
                if (auto* ksys_res = sead::DynamicCast<ksys::res::Resource>(mResource)) {
                    if (context)
                        ksys_res->setContext(context);
                    ok = ksys_res->finishParsing(context);
                }
                mStatus = ok ? Status::_14 : Status::_15;
                if (ok) {
                    adjustHeapAndArena();
                    mEvent.setSignal();
                    return true;
                }
            }
            adjust_heap_and_dec_ref();
            set_status_12 = false;
        }
    }

    if (set_status_12)
        mStatus = Status::_12;

    mEvent.setSignal();

    ksys::res::stubbedLogFunction();
    return false;
}

bool ResourceUnit::waitForTask1() {
    mTask1.wait();
    return true;
}

void ResourceUnit::adjustHeapAndArena() {
    if (mStatusFlags.isOn(StatusFlag::HasHeap)) {
        mStatusFlags.set(StatusFlag::_8);
        return;
    }

    if (mStatusFlags.isOn(StatusFlag::_8)) {
        auto* arena = mArena1;

        if (mStatusFlags.isOff(StatusFlag::_2)) {
            arena->addSize(mHeap ? mHeap->getSize() : 0);
            mStatusFlags.set(StatusFlag::_2);
        }

        if (mStatusFlags.isOff(StatusFlag::_4) &&
            mStatusFlags.isOff(StatusFlag::NeedToIncrementRefCount)) {
            arena->addSize2(mHeap ? mHeap->getSize() : 0);
            mStatusFlags.set(StatusFlag::_4);
            return;
        }

    } else {
        if (mStatusFlags.isOn(StatusFlag::_40000)) {
            ControlTaskRequest req{false};
            req.mHasHandle = false;
            req.mSynchronous = false;
            req.mLaneId = u8(res::ResourceMgrTask::LaneId::_10);
            req.mThread = res::ResourceMgrTask::instance()->getResourceMemoryThread();
            req.mDelegate = &res::ResourceMgrTask::instance()->getUnitAdjustHeapFn();
            req.mUserData = this;
            req.mName = "HeapAdjust";
            mTask2.submitRequest(req);
            return;
        }

        auto* arena = mArena1;

        if (mStatusFlags.isOff(StatusFlag::_2)) {
            arena->addSize(mHeap ? mHeap->getSize() : 0);
            mStatusFlags.set(StatusFlag::_2);
        }

        if (mStatusFlags.isOff(StatusFlag::_4) &&
            mStatusFlags.isOff(StatusFlag::NeedToIncrementRefCount)) {
            arena->addSize2(mHeap ? mHeap->getSize() : 0);
            mStatusFlags.set(StatusFlag::_4);
            return;
        }
    }
}

bool ResourceUnit::waitForTask1(const sead::TickSpan& span) {
    return mTask1.wait(span);
}

void ResourceUnit::detachFromHandle_(Handle* handle) {
    handle->setUnit(nullptr);
}

void ResourceUnit::setStatusFlag10000() {
    mStatusFlags.set(StatusFlag::_10000);
}

bool ResourceUnit::isStatusFlag10000Set() const {
    return mStatusFlags.isOn(StatusFlag::_10000);
}

// NON_MATCHING: codegen only: the inlined sead fixed-string helpers use different scratch
// registers and instruction scheduling (length accumulator, output-path spill, and direct vs.
// devirtualised assureTerminationImpl_ calls); control flow, call sequence and semantics match.
u32 ResourceUnit::readFilePathAndGetBufSize(sead::BufferedSafeString& path) {
    const bool flag1 = mFlags.isOn(Flag::_1);
    const bool flag2 = mFlags.isOn(Flag::_2);
    const bool flag4 = mFlags.isOn(Flag::_4);

    sead::FixedSafeString<32> ext;
    sead::FixedSafeString<32> small_ext;

    const s32 dot = mPath.rfindIndex(".");
    const sead::SafeString ext_str = mPath.getPart(dot + 1);
    if (ext_str.calcLength() > 31)
        return 0;

    ext.copy(ext_str);
    small_ext.format("s%s", ext.cstr());

    // The original keeps a separate path prefix object for each of the three
    // flag-dependent candidates (the prefix itself is always the same here).
    sead::FixedSafeString<384> base_default;
    sead::FixedSafeString<384> base1;
    sead::FixedSafeString<384> base2;
    base_default.copyAtWithTerminate(-1, mPath, dot + 1);
    base1.copyAtWithTerminate(-1, mPath, dot + 1);
    base2.copyAtWithTerminate(-1, mPath, dot + 1);

    {
        sead::FixedSafeString<384> candidate;
        if (flag1)
            candidate.copy(base1);
        else if (flag2)
            candidate.copy(base2);
        else
            candidate.copy(base_default);
        candidate.append(flag4 ? small_ext : ext);

        u32 size = determineHeapSize(candidate, flag4, flag1, flag2);
        if (size != 0) {
            path.copy(candidate);
            return size;
        }
    }

    if (!flag1 && !flag2 && !flag4)
        return 0;

    if ((flag1 || flag2) && flag4) {
        sead::FixedSafeString<384> candidate;
        candidate.copy(base_default);
        candidate.append(small_ext);

        u32 size = determineHeapSize(candidate, true, false, false);
        if (size != 0) {
            mFlags.reset(Flag::_1);
            mFlags.reset(Flag::_2);
            mFlags.set(Flag::_4);
            path.copy(candidate);
            return size;
        }
    }

    sead::FixedSafeString<384> candidate;
    candidate.copy(base_default);
    candidate.append(ext);

    u32 size = determineHeapSize(candidate, false, false, false);
    if (size == 0)
        return 0;

    mFlags.reset(Flag::_1);
    mFlags.reset(Flag::_2);
    mFlags.reset(Flag::_4);
    path.copy(candidate);
    stubbedLogFunction();

    sead::FormatFixedSafeString<256> message("↓↓↓\n読み込み成功したファイルパス : %s\n↑↑↑\n",
                                             candidate.cstr());
    util::PrintDebug(message);
    return size;
}

// NON_MATCHING: codegen only: the values held across the resource load calls (the resource
// manager, the file device / task instance and the decompressor) are assigned to different
// registers, which shifts a few independent pointer loads and the small stack slot holding the
// file size; the calls, branches and semantics are identical.
void ResourceUnit::load() {
    if (mFlags.isOff(Flag::_4)) {
        if (mLoadArg.device == sead::FileDeviceMgr::instance()->getMainFileDevice() ||
            mLoadArg.device == ResourceMgrTask::instance()->getOffsetReadFileDevice()) {
            mResource = sead::DynamicCast<sead::DirectResource>(
                sead::ResourceMgr::instance()->tryLoadWithoutDecomp(mLoadArg));
            nullsub_4709(mPath, false);
            if (return_0__())
                stubbedLogFunction();
        } else {
            mResource = sead::DynamicCast<sead::DirectResource>(
                sead::ResourceMgr::instance()->tryLoadWithoutDecomp(mLoadArg));
        }
    } else {
        auto* decompressor = ResourceMgrTask::instance()->getSzsDecompressor();
        if (mLoadArg.device == sead::FileDeviceMgr::instance()->getMainFileDevice() ||
            mLoadArg.device == ResourceMgrTask::instance()->getOffsetReadFileDevice()) {
            mResource =
                sead::DynamicCast<sead::DirectResource>(sead::ResourceMgr::instance()->tryLoad(
                    mLoadArg, sead::SafeString::cEmptyString, decompressor));
            nullsub_4709(mPath, true);
            if (return_0__())
                stubbedLogFunction();
        } else {
            mResource =
                sead::DynamicCast<sead::DirectResource>(sead::ResourceMgr::instance()->tryLoad(
                    mLoadArg, sead::SafeString::cEmptyString, decompressor));
        }
        ResourceMgrTask::instance()->unlockSzsDecompressorCS();
    }

    if (mResource)
        return;

    bool exists;
    {
        sead::FixedSafeString<256> path;
        sead::Path::getPathExceptDrive(&path, mLoadArg.path);
        mLoadArg.device->tryIsExistFile(&exists, path);
    }
    if (!exists) {
        (void)sead::DynamicCast<sead::ArchiveFileDevice>(mLoadArg.device);
        stubbedLogFunction();
        mStatusFlags.set(StatusFlag::FailedMaybe);
        return;
    }

    u32 file_size = 0;
    if (mFlags.isOff(Flag::_4)) {
        if (!mLoadArg.device->tryGetFileSize(&file_size, mLoadArg.path))
            return;
    } else {
        if (!ResourceMgrTask::instance()->getUncompressedSize(&file_size, mLoadArg.path,
                                                              mLoadArg.device))
            return;
    }

    if (file_size == 0) {
        stubbedLogFunction();
        mStatusFlags.set(StatusFlag::FileSizeIsZero);
        return;
    }

    if (mAllocSize != 0 && mAllocSize < file_size) {
        stubbedLogFunction();
        sead::FormatFixedSafeString<256> message(
            "↓↓↓\nファイルパス               : %s\nResourceBinder::allocSize  : "
            "%u\n実際の展開後バイナリサイズ : %u\n↑↑↑\n",
            mLoadArg.path.cstr(), mAllocSize, file_size);
        util::PrintDebug(message);
        mStatusFlags.set(StatusFlag::FileSizeExceedsAllocSize);
        return;
    }

    u32 max_alloc = mLoadArg.load_data_heap->getMaxAllocatableSize(8);
    bool too_large_for_heap = max_alloc < file_size;
    if (!too_large_for_heap) {
        if (auto* factory = sead::DynamicCast<EntryFactoryBase>(mLoadArg.factory)) {
            max_alloc = mLoadArg.instance_heap->getMaxAllocatableSize(8);
            too_large_for_heap = max_alloc < factory->getResourceSize();
        }
    }
    if (too_large_for_heap) {
        stubbedLogFunction();
        sead::FormatFixedSafeString<512> message(
            "↓↓↓\nファイルパス               : %s\nMaxAllocatableSize         : "
            "%d\n実際の展開後バイナリサイズ : %u\n↑↑↑\n",
            mLoadArg.path.cstr(), max_alloc, file_size);
        util::PrintDebug(message);
        mStatusFlags.set(StatusFlag::FileOrResInstanceTooLargeForHeap);
        return;
    }

    if (mStatusFlags.isOn(StatusFlag::LoadFromArchive)) {
        stubbedLogFunction();
        return;
    }

    if (mLoadArg.device->getLastRawError() >= 1) {
        stubbedLogFunction();
        retryLoadingResource30Times();
    }

    if (mResource)
        return;

    stubbedLogFunction();
    mStatusFlags.set(StatusFlag::LoadFailed);
}

// NON_MATCHING: codegen only: the argument struct and the output struct are placed at slightly
// different frame offsets, so this frame is one 16-byte slot larger and the same values are
// addressed relative to the frame pointer rather than the stack pointer. The loads, stores and
// calls are otherwise identical.
u32 ResourceUnit::readFilePathInternalAndGetBufSize(sead::SafeStringBase<char>& path,
                                                    bool flag4_try_decomp, bool flag1, bool flag2) {
    ResourceMgrTask::ResourceSizeInfo info;
    info.is_archive_file_dev2 = false;
    info.buffer_size = 0;
    info.alloc_size = 0;
    info.file_device = nullptr;

    ResourceMgrTask::GetResourceSizeInfoArg arg;
    arg.alloc_size = mAllocSize;
    arg.factory = static_cast<EntryFactoryBase*>(mLoadArg.factory);
    arg.file_device = mLoadArg.device;
    arg.load_data_alignment = mLoadArg.load_data_alignment;
    arg.archive_res = mArchiveRes;
    arg.str = path;
    arg.path = mPath;
    arg.flag1 = flag1;
    arg.flag4_try_decomp = flag4_try_decomp;
    arg.flag2 = flag2;

    ResourceMgrTask::instance()->getHeapSizeForResLoad(&info, &arg);
    mInfoAllocSize = info.alloc_size;

    if (info.buffer_size != 0) {
        mLoadArg.device = info.is_archive_file_dev2 ? nullptr : info.file_device;
        return info.buffer_size;
    }

    if (mArchiveRes) {
        const bool exists = mArchiveRes->getFile(path) != nullptr;
        if (exists)
            return 0;
        stubbedLogFunction();
        return 0;
    }

    if (!info.file_device)
        return 0;

    bool exists;
    if (!info.file_device->tryIsExistFile(&exists, path))
        return 0;
    if (exists)
        return 0;

    stubbedLogFunction();
    return 0;
}

// NON_MATCHING: codegen only: the MakeHeapArg and the temporary path string live at different
// frame offsets (frame-pointer relative vs. stack-pointer relative), which shifts the surrounding
// loads and stores; the calls, branches and semantics are identical.
bool ResourceUnit::readFilePathAndMakeHeapAndPrepareLoadIfArchive(void*) {
    if (returnFalse())
        stubbedLogFunction();

    mStatus = Status::_7;

    sead::FixedSafeString<384> path;
    const u32 size = readFilePathAndGetBufSize(path);
    const auto flags = mStatusFlags;

    if (size == 0) {
        mStatusFlags.set(StatusFlag::FailedMaybe);
        if (flags.isOn(StatusFlag::_80000)) {
            mRefCount.decrement();
            mStatusFlags.reset(StatusFlag::_80000);
            stubbedLogFunction();
        }

        mStatus = Status::_9;
        mEvent.setSignal();
        stubbedLogFunction();
        return false;
    }

    if (flags.isOff(StatusFlag::HasHeap)) {
        ResourceMgrTask::MakeHeapArg arg;
        arg.heap_size = size;
        arg.unit = this;
        arg.path = mPath;
        arg.arena = mLoadReqArena;
        arg.out_arena1 = &mArena1;
        arg.out_arena2 = &mArena2;

        sead::Heap* heap = ResourceMgrTask::instance()->makeHeapForUnit(arg);
        if (!heap) {
            mStatusFlags.set(StatusFlag::_80);
            if (mStatusFlags.isOn(StatusFlag::_80000)) {
                mRefCount.decrement();
                mStatusFlags.reset(StatusFlag::_80000);
                stubbedLogFunction();
            }

            mStatus = Status::_9;
            mEvent.setSignal();
            if (!mArena1 || !mArena1->isFlag1Set() || returnFalse())
                stubbedLogFunction();
            return false;
        }

        mLoadArg.instance_heap = heap;
        mLoadArg.load_data_heap = heap;
        mHeap = heap;
        if (returnFalse())
            stubbedLogFunction();
    } else {
        sead::Heap* heap = mHeap;
        if (heap->getMaxAllocatableSize(8) < size) {
            mStatusFlags.set(StatusFlag::_80);
            if (mStatusFlags.isOn(StatusFlag::_80000)) {
                mRefCount.decrement();
                mStatusFlags.reset(StatusFlag::_80000);
                stubbedLogFunction();
            }

            mStatus = Status::_9;
            mEvent.setSignal();
            stubbedLogFunction();
            return false;
        }

        mLoadArg.instance_heap = heap;
        mLoadArg.load_data_heap = heap;
        mHeap = heap;
        if (!heap) {
            if (mStatusFlags.isOn(StatusFlag::_80000)) {
                mRefCount.decrement();
                mStatusFlags.reset(StatusFlag::_80000);
                stubbedLogFunction();
            }
            stubbedLogFunction();
            return false;
        }
        if (returnFalse())
            stubbedLogFunction();
    }

    if (mStatusFlags.isOn(StatusFlag::NeedToIncrementRefCount) && !mArenaUnitListNode2.isLinked())
        mArena2->addUnit(this);

    if (mStatusFlags.isOn(StatusFlag::LoadFromArchive))
        prepareLoad();

    return true;
}

void ResourceUnit::retryLoadingResource30Times() {
    const sead::TickSpan span = sead::TickSpan::makeFromMilliSeconds(30);
    for (s32 i = 0; i < 30; ++i) {
        auto* resource = sead::DynamicCast<sead::DirectResource>(
            sead::ResourceMgr::instance()->tryLoadWithoutDecomp(mLoadArg));
        if (resource) {
            mResource = resource;
            return;
        }

        mResource = nullptr;
        if (mLoadArg.device->getLastRawError() >= 1)
            stubbedLogFunction();

        sead::Thread::sleep(span);
    }
}

// NON_MATCHING: codegen only: the inlined sead fixed-string helpers (assureTerminationImpl_,
// calcLength, copyAtWithTerminate and append) are register-allocated and scheduled differently, so
// the scratch registers and a few guard/length sequences differ; the call sequence, branches and
// semantics are identical.
bool ResourceUnit::prepareLoad() {
    if (returnFalse())
        stubbedLogFunction();

    const bool flag1 = mFlags.isOn(Flag::_1);
    const bool flag2 = mFlags.isOn(Flag::_2);
    const bool flag4 = mFlags.isOn(Flag::_4);

    sead::FixedSafeString<32> ext;
    sead::FixedSafeString<32> small_ext;

    const s32 dot = mPath.rfindIndex(".");
    const sead::SafeString ext_str = mPath.getPart(dot + 1);
    if (ext_str.calcLength() > 31)
        return false;

    ext.copy(ext_str);
    small_ext.format("s%s", ext.cstr());

    sead::FixedSafeString<384> base_default;
    sead::FixedSafeString<384> base1;
    sead::FixedSafeString<384> base2;
    base_default.copyAtWithTerminate(-1, mPath, dot + 1);
    base1.copyAtWithTerminate(-1, mPath, dot + 1);
    base2.copyAtWithTerminate(-1, mPath, dot + 1);

    sead::FixedSafeString<384> candidate;
    if (flag1)
        candidate.copy(base1);
    else if (flag2)
        candidate.copy(base2);
    else
        candidate.copy(base_default);
    candidate.append(flag4 ? small_ext : ext);

    mLoadArg.path = candidate;

    sead::FileDevice* device = mLoadArg.device;
    bool created_archive_device = false;
    if (!device) {
        device = ResourceMgrTask::instance()->getArchiveFileDev1();
        mLoadArg.device = device;
        created_archive_device = true;
    }

    if (sead::IsDerivedFrom<sead::ArchiveFileDevice>(device) &&
        mStatusFlags.isOn(StatusFlag::LoadReqField24IsTrue)) {
        mLoadArg.load_data_heap = nullptr;
    }

    if (auto* archive_device = sead::DynamicCast<sead::ArchiveFileDevice>(device)) {
        if (mArchiveRes)
            static_cast<ArchiveFileDevice*>(archive_device)->setArchive(mArchiveRes);
    }

    if (mLoadReqAllocSize != 0) {
        auto* offset_device = ResourceMgrTask::instance()->getOffsetReadFileDevice();
        offset_device->setFileDevice(mLoadArg.device);
        offset_device->setReadOffset(mLoadReqAllocSize);
        mLoadArg.device = offset_device;
    }

    if (mLoadReqField68)
        setResLoadArgAllocSize(mLoadReqField68);

    load();

    if (created_archive_device)
        mLoadArg.device = nullptr;

    mArchiveRes = nullptr;
    mArchiveResHandle.requestUnload();

    if (mLoadReqField68)
        clearResLoadArgAllocSize();

    if (auto* resource = sead::DynamicCast<ksys::res::Resource>(mResource)) {
        resource->mAllocSize = mLoadReqAllocSize;

        if (!resource->needsParse()) {
            adjustHeapAndArena();
            mStatus = Status::_8;
            mEvent.setSignal();
        } else if (resource->needsParse()) {
            if (static_cast<Context*>(mLoadReqField68))
                resource->setContext(static_cast<Context*>(mLoadReqField68));

            mStatus = Status::_8;
            mEvent.resetSignal();
        } else {
            if (mStatusFlags.isOn(StatusFlag::_80000)) {
                mRefCount.decrement();
                mStatusFlags.reset(StatusFlag::_80000);
                stubbedLogFunction();
            }

            mStatus = Status::_9;
            mEvent.setSignal();
        }
    } else if (mResource) {
        adjustHeapAndArena();
        mStatus = Status::_8;
        mEvent.setSignal();
    } else {
        if (mStatusFlags.isOn(StatusFlag::_80000)) {
            mRefCount.decrement();
            mStatusFlags.reset(StatusFlag::_80000);
            stubbedLogFunction();
        }

        mStatus = Status::_9;
        mEvent.setSignal();
    }

    if (returnFalse())
        stubbedLogFunction();

    return mStatus == Status::_8;
}

// NON_MATCHING: codegen only: the TaskRequest fields and the lane lookup are scheduled in a
// different order and the lookup keeps the default zero-initialisation of mLaneId; the calls,
// branches and semantics are identical.
void ResourceUnit::requestPrepareLoad(TaskPostRunResult* result, const TaskPostRunContext& ctx) {
    if (!mHeap || mStatus != Status::_7)
        return;

    const u8 lane = ctx.mTask->getLaneId();

    TaskRequest req;
    req.mHasHandle = true;
    req.mSynchronous = false;

    switch (lane) {
    case 1:
    case 2:
        req.mLaneId = 0;
        break;
    case 3:
    case 4:
        req.mLaneId = 1;
        break;
    case 5:
    case 6:
        req.mLaneId = 2;
        break;
    default:
        req.mLaneId = 0xff;
        break;
    }

    req.mThread = ResourceMgrTask::instance()->getResourceMemoryThread();
    req.mDelegate = &ResourceMgrTask::instance()->getUnitPrepareLoadFn();
    req.mUserData = this;
    req.mName = mPath;

    if (ctx.mTask->submitRequest(req))
        result->setResult(true);
}

bool ResourceUnit::destroyResource() {
    switch (mStatus) {
    case Status::_5:
    case Status::_14:
    case Status::_15:
        break;
    default:
        mStatus = Status::_11;
        return false;
    }

    auto* resource = mResource;
    if (!resource) {
        mStatus = Status::_11;
        return false;
    }

    if (auto* ksys_resource = sead::DynamicCast<ksys::res::Resource>(resource)) {
        mStatus = Status::_6;
        if (!ksys_resource->m7()) {
            mStatus = Status::_5;
            stubbedLogFunction();
            return false;
        }
    }

    mCounter.storeNonAtomic(0);
    mEvent.resetSignal();
    mStatus = Status::_11;
    return true;
}

// NON_MATCHING: codegen only: the shared finalize/onDestroy sequences are merged and laid out
// differently (the original compiler shares the tail blocks, this build duplicates and interleaves
// them); the calls, branches and semantics are identical.
bool ResourceUnit::clearCacheUnloadDestroyDev() {
    sead::ScopedCurrentHeapSetter heap_setter(mHeap);

    if (mRefCount >= 1) {
        stubbedLogFunction();
        return false;
    }

    if (mStatus == Status::_1)
        return false;

    if (returnFalse())
        stubbedLogFunction();

    if (mFileDevice) {
        mFileDevice->~FileDevice();
        mFileDevice = nullptr;
    }

    switch (mStatus) {
    case Status::_10:
    case Status::_13:
        mEvent.wait();
        [[fallthrough]];

    case Status::_14:
    case Status::_15:
        if (!destroyResource()) {
            if (returnFalse())
                stubbedLogFunction();
            return false;
        }
        [[fallthrough]];

    case Status::_11:
    case Status::_12:
        if (mStatus == Status::_11 || mStatus == Status::_12) {
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::_4;
                if (!resource->finalize())
                    mStatus = Status::_3;
                mCounter.storeNonAtomic(0);
                mEvent.resetSignal();
            }
        }
        mStatus = Status::_8;
        if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
            mStatus = Status::_2;
            resource->onDestroy();
        }
        mStatus = Status::_0;
        break;

    case Status::_5:
        if (returnFalse())
            stubbedLogFunction();
        if (destroyResource())
            break;
        if (returnFalse())
            stubbedLogFunction();
        return false;

    case Status::_7:
        mTask1.removeFromQueue();
        mArchiveRes = nullptr;
        mArchiveResHandle.requestUnload();
        if (mTask1.getStatus() != Task::Status::RemovedFromQueue &&
            (mStatus.value() & ~1) == Status::_8) {
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::_2;
                resource->onDestroy();
            }
        }
        mStatus = Status::_0;
        break;

    case Status::_8:
    case Status::_9:
        if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
            mStatus = Status::_2;
            resource->onDestroy();
        }
        mStatus = Status::_0;
        break;

    default:
        break;
    }

    mStatus = Status::_1;

    if (mHeap) {
        mTask2.removeFromQueue();

        if (mStatusFlags.isOn(StatusFlag::_2)) {
            mArena1->addSize(-(mHeap ? mHeap->getSize() : 0));
            mStatusFlags.reset(StatusFlag::_2);
        }

        if (mStatus == Status::_1 && mResource) {
            sead::ResourceMgr::instance()->unload(mResource);
            mResource = nullptr;
        }

        ResourceMgrTask::instance()->removeUnitFromArena(&mHeap, this, mArena2);
        mHeap = nullptr;
    }

    if (returnFalse())
        stubbedLogFunction();

    return true;
}

// NON_MATCHING: codegen only: the two status switches and their shared finalize/onDestroy tails
// are laid out differently (different register allocation and block ordering); the calls, branches
// and semantics are identical.
bool ResourceUnit::unload() {
    sead::ScopedCurrentHeapSetter heap_setter(mHeap);

    if (mStatusFlags.isOn(StatusFlag::_4)) {
        mArena1->addSize2(-(mHeap ? mHeap->getSize() : 0));
        mStatusFlags.reset(StatusFlag::_4);
    }

    if (returnFalse())
        stubbedLogFunction();

    if (mStatusFlags.isOn(StatusFlag::DeferredUnload)) {
        switch (mStatus) {
        case Status::_0:
            if (mTask1.getStatus() != Task::Status::RemovedFromQueue)
                break;
            stubbedLogFunction();
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            if (returnFalse())
                stubbedLogFunction();
            break;

        case Status::_5:
            if (returnFalse())
                stubbedLogFunction();
            if (destroyResource())
                break;
            if (returnFalse())
                stubbedLogFunction();
            return false;

        case Status::_9:
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::_2;
                resource->onDestroy();
            }
            mStatus = Status::_0;
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            if (returnFalse())
                stubbedLogFunction();
            break;

        case Status::_10:
            mEvent.wait();
            if (mStatus == Status::_14) {
                if (destroyResource())
                    break;
                if (returnFalse())
                    stubbedLogFunction();
                return false;
            }
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            if (mStatus != Status::_15) {
                mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
                if (returnFalse())
                    stubbedLogFunction();
                break;
            }
            [[fallthrough]];

        case Status::_15:
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            if (!destroyResource()) {
                if (returnFalse())
                    stubbedLogFunction();
                return false;
            }
            [[fallthrough]];

        case Status::_12:
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            if (mStatus == Status::_11 || mStatus == Status::_12) {
                if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                    mStatus = Status::_4;
                    if (!resource->finalize())
                        mStatus = Status::_3;
                    mCounter.storeNonAtomic(0);
                    mEvent.resetSignal();
                }
            }
            mStatus = Status::_8;
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::_2;
                resource->onDestroy();
            }
            mStatus = Status::_0;
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            if (returnFalse())
                stubbedLogFunction();
            break;

        case Status::_13:
            mEvent.wait();
            if (mStatus == Status::_15) {
                mStatusFlags.reset(StatusFlag::DeferredUnload);
                if (!destroyResource()) {
                    if (returnFalse())
                        stubbedLogFunction();
                    return false;
                }
                if (mStatus == Status::_11 || mStatus == Status::_12) {
                    if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                        mStatus = Status::_4;
                        if (!resource->finalize())
                            mStatus = Status::_3;
                        mCounter.storeNonAtomic(0);
                        mEvent.resetSignal();
                    }
                }
                mStatus = Status::_8;
                if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                    mStatus = Status::_2;
                    resource->onDestroy();
                }
                mStatus = Status::_0;
                mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
                if (returnFalse())
                    stubbedLogFunction();
                break;
            }
            if (mStatus != Status::_14)
                break;
            if (destroyResource())
                break;
            if (returnFalse())
                stubbedLogFunction();
            return false;

        case Status::_14:
            if (destroyResource())
                break;
            if (returnFalse())
                stubbedLogFunction();
            return false;

        default:
            break;
        }
    } else {
        switch (mStatus) {
        case Status::_10:
        case Status::_13:
            mEvent.wait();
            [[fallthrough]];

        case Status::_5:
        case Status::_14:
        case Status::_15:
            if (mStatus == Status::_5 && returnFalse())
                stubbedLogFunction();
            if (!destroyResource()) {
                if (returnFalse())
                    stubbedLogFunction();
                return false;
            }
            [[fallthrough]];

        case Status::_11:
        case Status::_12:
            if (mStatus == Status::_11 || mStatus == Status::_12) {
                if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                    mStatus = Status::_4;
                    if (!resource->finalize())
                        mStatus = Status::_3;
                    mCounter.storeNonAtomic(0);
                    mEvent.resetSignal();
                }
            }
            mStatus = Status::_8;
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::_2;
                resource->onDestroy();
            }
            mStatus = Status::_0;
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            break;

        case Status::_7:
            mTask1.removeFromQueue();
            mArchiveRes = nullptr;
            mArchiveResHandle.requestUnload();
            if (mTask1.getStatus() != Task::Status::RemovedFromQueue &&
                (mStatus.value() & ~1) == Status::_8) {
                if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                    mStatus = Status::_2;
                    resource->onDestroy();
                }
            }
            mStatus = Status::_0;
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            break;

        case Status::_8:
        case Status::_9:
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::_2;
                resource->onDestroy();
            }
            mStatus = Status::_0;
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            break;

        default:
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            break;
        }
    }

    if (mCacheFlags.isOn(CacheFlag::IsLinkedToCache)) {
        mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
        if (mStatusFlags.isOn(StatusFlag::DeferredUnload) && mArena2)
            mArena2->addUnit(this);
    } else {
        mStatusFlags.set(StatusFlag::_10000);
        clearCacheUnloadDestroyDev();
    }

    if (returnFalse())
        stubbedLogFunction();

    return true;
}

// NON_MATCHING: codegen only: clang lowers the status switch to a bit-test on the status value
// instead of the original jump table; the calls, branches and semantics are identical.
bool ResourceUnit::unloadForSync() {
    lockCacheCriticalSection();

    if (returnFalse())
        stubbedLogFunction();

    mRefCount.decrement();

    if (mStatusFlags.isOn(StatusFlag::_80000) && mRefCount == 1) {
        if (ResourceMgrTask::instance()->isFlag4Set() && mStatusFlags.isOn(StatusFlag::_80000)) {
            mRefCount.decrement();
            mStatusFlags.reset(StatusFlag::_80000);
            stubbedLogFunction();
        }
    }

    if (mRefCount == 0) {
        const auto erase_cache = [&] {
            if (mCache)
                mCache->eraseUnit(this);
            else
                stubbedLogFunction();
            mStatusFlags.reset(StatusFlag::DeferredUnload);
        };

        if (mStatusFlags.isOff(StatusFlag::DeferredUnload)) {
            erase_cache();
        } else {
            switch (mStatus) {
            case Status::_9:
            case Status::_12:
            case Status::_15:
                erase_cache();
                break;
            case Status::_10:
            case Status::_13:
                mEvent.wait();
                if (mStatus == Status::_15)
                    erase_cache();
                break;
            default:
                break;
            }
        }
    }

    if (returnFalse())
        stubbedLogFunction();

    unlockCacheCriticalSection();
    return true;
}

bool ResourceUnit::clearCacheForSync(bool) {
    lockCacheCriticalSection();

    if (returnFalse())
        stubbedLogFunction();

    if (mRefCount >= 1) {
        stubbedLogFunction();
        return false;
    }

    if (mCache)
        mCache->eraseUnit(this);
    else
        stubbedLogFunction();

    if (returnFalse())
        stubbedLogFunction();

    unlockCacheCriticalSection();
    return true;
}

void clearCacheAndDeleteUnit(ResourceUnit* unit, TaskPostRunResult* result,
                             const TaskPostRunContext& ctx) {
    if (returnFalse())
        stubbedLogFunction();

    if (unit->getStatus() != ResourceUnit::Status::_5) {
        ResourceUnit* p_unit = unit;
        ResourceMgrTask::instance()->requestDeleteUnit(&p_unit);
        result->setResult(false);
        if (returnFalse())
            stubbedLogFunction();
        return;
    }

    bool success;
    if (ctx.mCancelled) {
        if (returnFalse())
            stubbedLogFunction();
        success = false;
    } else {
        {
            ControlTaskRequest req;
            req.mHasHandle = true;
            req.mSynchronous = false;
            req.mLaneId = u8(ResourceMgrTask::LaneId::_9);
            req.mThread = ResourceMgrTask::instance()->getResourceMemoryThread();
            req.mDelegate = &ResourceMgrTask::instance()->getUnitClearCacheFn().fn;
            req.mUserData = unit;
            req.mPostRunCallback = &ResourceMgrTask::instance()->getUnitClearCacheFn().cb;
            req.mName = "ClearCache";
            ctx.mTask->submitRequest(req);
        }

        if (returnFalse())
            stubbedLogFunction();
        success = true;
    }
    result->setResult(success);
}

}  // namespace ksys::res
