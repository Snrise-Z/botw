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
    : mArena(arg.arena), mLoadReqArena(arg.load_req->mArena), mContext(arg.load_req->mContext),
      mCache(arg.cache), mFileDevice(arg.load_req->mFileDevice),
      mDataOffset(arg.load_req->mDataOffset), mAllocSize(arg.alloc_size), mPath(arg.path),
      mHeap(arg.heap) {
    init(arg);
}

ResourceUnit::ResourceUnit() = default;

bool ResourceUnit::init(const ResourceUnit::InitArg& arg) {
    mCacheFlags.makeAllZero();
    mFlags.makeAllZero();
    mStatusFlags.makeAllZero();
    mStatus = Status::Idle;
    mArena = arg.arena;
    mArena1 = nullptr;
    mArena2 = nullptr;
    mLoadReqArena = arg.load_req->mArena;
    mArchiveRes = nullptr;
    mResource = nullptr;
    mContext = arg.load_req->mContext;
    mCache = arg.cache;
    mFileDevice = arg.load_req->mFileDevice;
    mDataOffset = arg.load_req->mDataOffset;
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
        request.mHasHandle = true;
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
    mStatusFlags.change(StatusFlag::UseInstanceHeap, arg.load_req->mUseInstanceHeap);

    mFlags.change(Flag::PathVariant1, arg.path_variant1);
    mFlags.change(Flag::PathVariant2, arg.path_variant2);
    mFlags.change(Flag::Compressed, arg.compressed);

#ifdef MATCHING_HACK_NX_CLANG
    mStatusFlags.change(StatusFlag::DeferredUnload,
                        arg.defer_unload &&
                            !*static_cast<const volatile bool*>(&arg.reserve_ref_count));
#else
    mStatusFlags.change(StatusFlag::DeferredUnload, arg.defer_unload && !arg.reserve_ref_count);
#endif
    mStatusFlags.change(StatusFlag::DeferredHeapAdjust, arg.load_req->mDeferHeapAdjust);
    mStatusFlags.change(StatusFlag::HasHeap, arg.heap != nullptr);
    mStatusFlags.change(StatusFlag::RefCountReserved, arg.reserve_ref_count);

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

    if (mStatusFlags.isOn(StatusFlag::RefCountReserved)) {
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
    ResourceUnit::Status::Loaded,        ResourceUnit::Status::Parsed,
    ResourceUnit::Status::Parsed,        ResourceUnit::Status::ParseFinished,
    ResourceUnit::Status::ParseFinished,
};

// NON_MATCHING: ldr + sxtw -> ldrsw
void ResourceUnit::updateStatus() {
    const s32 idx = mStatus;
    if (Status::Destroying <= idx && idx <= Status::ResourceDestroying)
        mStatus = sUnitStatusTransitionTable[idx];
}

bool ResourceUnit::isTask1NotQueued() const {
    return mTask1.getStatus() == Task::Status::RemovedFromQueue;
}

bool ResourceUnit::isIdle() const {
    return mStatus == Status::Idle;
}

bool ResourceUnit::isTask1ActiveOrLoading() const {
    if (!mTask1.isInactive())
        return true;
    if (isTask1NotQueued())
        return false;
    return mStatus == Status::Loading;
}

bool ResourceUnit::isUnloaded() const {
    return mStatus == Status::Unloaded;
}

bool ResourceUnit::needsParse() const {
    auto* res = sead::DynamicCast<Resource>(mResource);
    if (mStatus != Status::Loaded && mStatus != Status::Parsed)
        return false;
    return res && res->needsParse();
}

bool ResourceUnit::isLoadOrParseFailed() const {
    return mStatus == Status::LoadFailed || mStatus == Status::ParseFailed ||
           mStatus == Status::ParseFinishFailed;
}

// NON_MATCHING: branching for the second if
bool ResourceUnit::isParseOk() const {
    auto* ksys_res = sead::DynamicCast<res::Resource>(mResource);

    const auto status = mStatus.value();

    if (status == Status::ParseFinished)
        return true;

    if (status == Status::Loaded && !ksys_res)
        return mResource != nullptr;

    if (status == Status::Loaded && ksys_res)
        return !ksys_res->needsParse();

    return false;
}

bool ResourceUnit::isNeedToIncrementRefCountSet() const {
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
    mStatus = Status::Loading;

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
        if (mStatusFlags.isOn(StatusFlag::RefCountReserved)) {
            mRefCount.decrement();
            mStatusFlags.reset(StatusFlag::RefCountReserved);
            ksys::res::stubbedLogFunction();
        }
    };

    if (isParseOk())
        return true;

    if (mCounter.increment() >= 1) {
        mEvent.wait();
        if (mStatus != Status::ParseFinishFailed && mStatus != Status::ParseFailed)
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

        bool finish_parsing = mStatus != Status::Loaded;
        if (!finish_parsing) {
            auto* heap = mHeap;
            mStatus = Status::Parsing;
            if (context)
                res->setContext(context);

            if (res->parse(context, heap)) {
                mStatus = Status::Parsed;
                finish_parsing = true;
            } else {
                adjust_heap_and_dec_ref();
            }
        }

        if (finish_parsing) {
            mStatus = Status::FinishingParse;
            if (mResource) {
                bool ok = true;
                if (auto* ksys_res = sead::DynamicCast<ksys::res::Resource>(mResource)) {
                    if (context)
                        ksys_res->setContext(context);
                    ok = ksys_res->finishParsing(context);
                }
                mStatus = ok ? Status::ParseFinished : Status::ParseFinishFailed;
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
        mStatus = Status::ParseFailed;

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
        mStatusFlags.set(StatusFlag::HeapSizeAccounted);
        return;
    }

    if (mStatusFlags.isOn(StatusFlag::HeapSizeAccounted)) {
        auto* arena = mArena1;

        if (mStatusFlags.isOff(StatusFlag::ArenaSizeAdded)) {
            arena->addSize(mHeap ? mHeap->getSize() : 0);
            mStatusFlags.set(StatusFlag::ArenaSizeAdded);
        }

        if (mStatusFlags.isOff(StatusFlag::ArenaSize2Added) &&
            mStatusFlags.isOff(StatusFlag::NeedToIncrementRefCount)) {
            arena->addSize2(mHeap ? mHeap->getSize() : 0);
            mStatusFlags.set(StatusFlag::ArenaSize2Added);
            return;
        }

    } else {
        if (mStatusFlags.isOn(StatusFlag::DeferredHeapAdjust)) {
            ControlTaskRequest req{false};
            req.mHasHandle = false;
            req.mSynchronous = false;
            req.mLaneId = u8(res::ResourceMgrTask::LaneId::Lane10);
            req.mThread = res::ResourceMgrTask::instance()->getResourceMemoryThread();
            req.mDelegate = &res::ResourceMgrTask::instance()->getUnitAdjustHeapFn();
            req.mUserData = this;
            req.mName = "HeapAdjust";
            mTask2.submitRequest(req);
            return;
        }

        auto* arena = mArena1;

        if (mStatusFlags.isOff(StatusFlag::ArenaSizeAdded)) {
            arena->addSize(mHeap ? mHeap->getSize() : 0);
            mStatusFlags.set(StatusFlag::ArenaSizeAdded);
        }

        if (mStatusFlags.isOff(StatusFlag::ArenaSize2Added) &&
            mStatusFlags.isOff(StatusFlag::NeedToIncrementRefCount)) {
            arena->addSize2(mHeap ? mHeap->getSize() : 0);
            mStatusFlags.set(StatusFlag::ArenaSize2Added);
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

void ResourceUnit::setCacheClearRequested() {
    mStatusFlags.set(StatusFlag::CacheClearRequested);
}

bool ResourceUnit::isCacheClearRequested() const {
    return mStatusFlags.isOn(StatusFlag::CacheClearRequested);
}

// NON_MATCHING: codegen only: with the original's maximum-alignment clamp and EntryFactoryBase
// cast in place, the remaining differences are that clang lowers the status switch to range
// checks instead of the original jump table, assigns the heap, alignment and resource temporaries
// to different registers, and evaluates the heap-size sum in 32-bit rather than 64-bit, so a few
// independent loads and helper calls are scheduled differently.
void ResourceUnit::reallocate(void* buffer) {
    if (returnFalse())
        stubbedLogFunction();

    // The alignment used for the relocated resource's data buffer. Compressed resources keep the
    // absolute alignment while uncompressed ones preserve its sign; the alignment is clamped to a
    // minimum of 32, as the loader does.
    const s32 alignment = mLoadArg.load_data_alignment;
    const s32 signed_alignment =
        sead::Mathi::fitSign(sead::Mathi::max(sead::Mathi::abs(alignment), 32), alignment);
    const s32 positive_alignment = sead::Mathi::max(alignment, 32);
    const s32 load_data_alignment =
        mFlags.isOn(Flag::Compressed) ? positive_alignment : signed_alignment;

    sead::Heap* heap = mHeap;
    if (!heap) {
        stubbedLogFunction();
        return;
    }

    const u32 size = heap->getSize() + load_data_alignment + 8;
    if (size == 0) {
        stubbedLogFunction();
        return;
    }

    // Try to give the relocated resource a fresh dual heap; if that is not possible, fall back to
    // rebuilding it on its current heap.
    sead::Heap* new_heap;
    if (mArena2->isFreeBlockAvailable(heap, size)) {
        new_heap =
            mArena2->makeDualHeap(size, mPath, sead::Heap::cHeapDirection_Forward, nullptr, true);
    } else if (mArena2->isDefragmentationPossible(heap, size)) {
        new_heap = nullptr;
    } else {
        if (returnFalse())
            stubbedLogFunction();
        return;
    }

    switch (mStatus) {
    case Status::Loading:
        mTask1.removeFromQueue();
        mArchiveRes = nullptr;
        mArchiveResHandle.requestUnload();
        if (mTask1.getStatus() == Task::Status::RemovedFromQueue) {
            mStatus = Status::Idle;
            stubbedLogFunction();
            return;
        }
        if ((mStatus.value() & ~1) == Status::Loaded) {
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::Destroying;
                resource->onDestroy();
            }
        }
        mStatus = Status::Idle;
        break;

    case Status::Parsed:
    case Status::ParseFailed:
        if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
            mStatus = Status::Finalizing;
            if (!resource->finalize())
                mStatus = Status::FinalizeFailed;
            mCounter.storeNonAtomic(0);
            mEvent.resetSignal();
        }
        mStatus = Status::Loaded;
        [[fallthrough]];

    case Status::Loaded:
    case Status::LoadFailed:
        if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
            mStatus = Status::Destroying;
            resource->onDestroy();
        }
        mStatus = Status::Idle;
        break;

    case Status::Idle:
    case Status::Unloaded:
    case Status::Destroying:
    case Status::FinalizeFailed:
    case Status::Finalizing:
    case Status::ResourceDestroyPending:
    case Status::ResourceDestroying:
    case Status::Parsing:
    case Status::FinishingParse:
    case Status::ParseFinished:
    case Status::ParseFinishFailed:
    default:
        stubbedLogFunction();
        return;
    }

    u32 resource_size = 0;
    if (auto* resource = sead::DynamicCast<sead::DirectResource>(mResource)) {
        resource_size = resource->getRawSize();
        if (new_heap) {
            u8* data;
            if (auto* factory = sead::DynamicCast<EntryFactoryBase>(mLoadArg.factory)) {
                auto* instance = factory->newResource_(new_heap, 8);
                data = new (new_heap, load_data_alignment) u8[resource_size];
                if (instance) {
                    sead::ScopedCurrentHeapSetter setter(new_heap);
                    delete instance;
                }
            } else {
                data = new (new_heap, load_data_alignment) u8[resource_size];
            }
            memcpy(data, resource->getRawData(), resource_size);
            mLoadArg.load_data_buffer = data;
        } else {
            memcpy(buffer, resource->getRawData(), resource_size);
        }
    } else {
        stubbedLogFunction();
    }

    mStatus = Status::Unloaded;

    if (mHeap) {
        mTask2.removeFromQueue();

        if (mStatusFlags.isOn(StatusFlag::ArenaSizeAdded)) {
            mArena1->addSize(-s32(mHeap->getSize()));
            mStatusFlags.reset(StatusFlag::ArenaSizeAdded);
        }

        {
            sead::ScopedCurrentHeapSetter heap_setter(mHeap);
            if (mStatus == Status::Unloaded && mResource) {
                sead::ResourceMgr::instance()->unload(mResource);
                mResource = nullptr;
            }
        }
        ResourceMgrTask::instance()->removeUnitFromArena(&mHeap, nullptr, mArena2);
        mHeap = nullptr;
    }

    mArchiveRes = nullptr;
    mLoadArg.load_data_buffer_size = resource_size;
    mAllocSize = resource_size;

    if (new_heap) {
        mHeap = new_heap;
        mLoadArg.instance_heap = new_heap;
        mLoadArg.load_data_heap = new_heap;
    } else {
        new_heap =
            mArena2->makeDualHeap(size, mPath, sead::Heap::cHeapDirection_Forward, nullptr, true);
        if (!new_heap)
            return;

        mHeap = new_heap;
        mLoadArg.instance_heap = new_heap;
        mLoadArg.load_data_heap = new_heap;

        if (buffer) {
            sead::DirectResource* instance = nullptr;
            if (auto* factory = sead::DynamicCast<EntryFactoryBase>(mLoadArg.factory))
                instance = factory->newResource_(mHeap, 8);

            auto* data = new (mHeap, load_data_alignment) u8[resource_size];
            if (instance) {
                sead::ScopedCurrentHeapSetter setter(mHeap);
                delete instance;
            }
            memcpy(data, buffer, resource_size);
            mLoadArg.load_data_buffer = data;
        }
    }

    sead::ResourceMgr::CreateArg create_arg;
    create_arg.buffer = mLoadArg.load_data_buffer;
    create_arg.file_size = resource_size;
    create_arg.buffer_size = resource_size;
    create_arg.need_unload = true;
    create_arg.factory = mLoadArg.factory;
    create_arg.heap = new_heap;
    create_arg.alignment = 8;

    // The original casts the result of create() with sead::DynamicCast<sead::Resource>; the unit
    // stores its resource as sead::DirectResource*, and load() does the same, so cast to that.
    mResource =
        sead::DynamicCast<sead::DirectResource>(sead::ResourceMgr::instance()->create(create_arg));

    if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
        resource->mAllocSize = mDataOffset;
        if (!resource->needsParse()) {
            mHeap->adjust();
            mEvent.setSignal();
        }
    } else if (mResource) {
        mHeap->adjust();
        mEvent.setSignal();
    }

    mStatus = Status::Loaded;
    if (mRefCount == 0)
        mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
    mStatusFlags.set(StatusFlag::ResourceReallocated);

    if (returnFalse())
        stubbedLogFunction();
}

// NON_MATCHING: codegen only: the inlined sead fixed-string helpers use different scratch
// registers and instruction scheduling (length accumulator, output-path spill, and direct vs.
// devirtualised assureTerminationImpl_ calls); control flow, call sequence and semantics match.
u32 ResourceUnit::readFilePathAndGetBufSize(sead::BufferedSafeString& path) {
    const bool path_variant1 = mFlags.isOn(Flag::PathVariant1);
    const bool path_variant2 = mFlags.isOn(Flag::PathVariant2);
    const bool compressed = mFlags.isOn(Flag::Compressed);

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
        if (path_variant1)
            candidate.copy(base1);
        else if (path_variant2)
            candidate.copy(base2);
        else
            candidate.copy(base_default);
        candidate.append(compressed ? small_ext : ext);

        u32 size = determineHeapSize(candidate, compressed, path_variant1, path_variant2);
        if (size != 0) {
            path.copy(candidate);
            return size;
        }
    }

    if (!path_variant1 && !path_variant2 && !compressed)
        return 0;

    if ((path_variant1 || path_variant2) && compressed) {
        sead::FixedSafeString<384> candidate;
        candidate.copy(base_default);
        candidate.append(small_ext);

        u32 size = determineHeapSize(candidate, true, false, false);
        if (size != 0) {
            mFlags.reset(Flag::PathVariant1);
            mFlags.reset(Flag::PathVariant2);
            mFlags.set(Flag::Compressed);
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

    mFlags.reset(Flag::PathVariant1);
    mFlags.reset(Flag::PathVariant2);
    mFlags.reset(Flag::Compressed);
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
    if (mFlags.isOff(Flag::Compressed)) {
        if (mLoadArg.device == sead::FileDeviceMgr::instance()->getMainFileDevice() ||
            mLoadArg.device == ResourceMgrTask::instance()->getOffsetReadFileDevice()) {
            mResource = sead::DynamicCast<sead::DirectResource>(
                sead::ResourceMgr::instance()->tryLoadWithoutDecomp(mLoadArg));
            stubbedLogFileLoad(mPath, false);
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
            stubbedLogFileLoad(mPath, true);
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
    if (mFlags.isOff(Flag::Compressed)) {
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
                                                    bool compressed, bool path_variant1,
                                                    bool path_variant2) {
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
    arg.path_variant1 = path_variant1;
    arg.compressed = compressed;
    arg.path_variant2 = path_variant2;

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

    mStatus = Status::Loading;

    sead::FixedSafeString<384> path;
    const u32 size = readFilePathAndGetBufSize(path);
    const auto flags = mStatusFlags;

    if (size == 0) {
        mStatusFlags.set(StatusFlag::FailedMaybe);
        if (flags.isOn(StatusFlag::RefCountReserved)) {
            mRefCount.decrement();
            mStatusFlags.reset(StatusFlag::RefCountReserved);
            stubbedLogFunction();
        }

        mStatus = Status::LoadFailed;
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
            mStatusFlags.set(StatusFlag::HeapAllocFailed);
            if (mStatusFlags.isOn(StatusFlag::RefCountReserved)) {
                mRefCount.decrement();
                mStatusFlags.reset(StatusFlag::RefCountReserved);
                stubbedLogFunction();
            }

            mStatus = Status::LoadFailed;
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
            mStatusFlags.set(StatusFlag::HeapAllocFailed);
            if (mStatusFlags.isOn(StatusFlag::RefCountReserved)) {
                mRefCount.decrement();
                mStatusFlags.reset(StatusFlag::RefCountReserved);
                stubbedLogFunction();
            }

            mStatus = Status::LoadFailed;
            mEvent.setSignal();
            stubbedLogFunction();
            return false;
        }

        mLoadArg.instance_heap = heap;
        mLoadArg.load_data_heap = heap;
        mHeap = heap;
        if (!heap) {
            if (mStatusFlags.isOn(StatusFlag::RefCountReserved)) {
                mRefCount.decrement();
                mStatusFlags.reset(StatusFlag::RefCountReserved);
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

    const bool path_variant1 = mFlags.isOn(Flag::PathVariant1);
    const bool path_variant2 = mFlags.isOn(Flag::PathVariant2);
    const bool compressed = mFlags.isOn(Flag::Compressed);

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
    if (path_variant1)
        candidate.copy(base1);
    else if (path_variant2)
        candidate.copy(base2);
    else
        candidate.copy(base_default);
    candidate.append(compressed ? small_ext : ext);

    mLoadArg.path = candidate;

    sead::FileDevice* device = mLoadArg.device;
    bool created_archive_device = false;
    if (!device) {
        device = ResourceMgrTask::instance()->getArchiveFileDev1();
        mLoadArg.device = device;
        created_archive_device = true;
    }

    if (sead::IsDerivedFrom<sead::ArchiveFileDevice>(device) &&
        mStatusFlags.isOn(StatusFlag::UseInstanceHeap)) {
        mLoadArg.load_data_heap = nullptr;
    }

    if (auto* archive_device = sead::DynamicCast<sead::ArchiveFileDevice>(device)) {
        if (mArchiveRes)
            static_cast<ArchiveFileDevice*>(archive_device)->setArchive(mArchiveRes);
    }

    if (mDataOffset != 0) {
        auto* offset_device = ResourceMgrTask::instance()->getOffsetReadFileDevice();
        offset_device->setFileDevice(mLoadArg.device);
        offset_device->setReadOffset(mDataOffset);
        mLoadArg.device = offset_device;
    }

    if (mContext)
        setResLoadArgAllocSize(mContext);

    load();

    if (created_archive_device)
        mLoadArg.device = nullptr;

    mArchiveRes = nullptr;
    mArchiveResHandle.requestUnload();

    if (mContext)
        clearResLoadArgAllocSize();

    if (auto* resource = sead::DynamicCast<ksys::res::Resource>(mResource)) {
        resource->mAllocSize = mDataOffset;

        if (!resource->needsParse()) {
            adjustHeapAndArena();
            mStatus = Status::Loaded;
            mEvent.setSignal();
        } else if (resource->needsParse()) {
            if (static_cast<Context*>(mContext))
                resource->setContext(static_cast<Context*>(mContext));

            mStatus = Status::Loaded;
            mEvent.resetSignal();
        } else {
            if (mStatusFlags.isOn(StatusFlag::RefCountReserved)) {
                mRefCount.decrement();
                mStatusFlags.reset(StatusFlag::RefCountReserved);
                stubbedLogFunction();
            }

            mStatus = Status::LoadFailed;
            mEvent.setSignal();
        }
    } else if (mResource) {
        adjustHeapAndArena();
        mStatus = Status::Loaded;
        mEvent.setSignal();
    } else {
        if (mStatusFlags.isOn(StatusFlag::RefCountReserved)) {
            mRefCount.decrement();
            mStatusFlags.reset(StatusFlag::RefCountReserved);
            stubbedLogFunction();
        }

        mStatus = Status::LoadFailed;
        mEvent.setSignal();
    }

    if (returnFalse())
        stubbedLogFunction();

    return mStatus == Status::Loaded;
}

// NON_MATCHING: codegen only: the TaskRequest fields and the lane lookup are scheduled in a
// different order and the lookup keeps the default zero-initialisation of mLaneId; the calls,
// branches and semantics are identical.
void ResourceUnit::requestPrepareLoad(TaskPostRunResult* result, const TaskPostRunContext& ctx) {
    if (!mHeap || mStatus != Status::Loading)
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
    case Status::ResourceDestroyPending:
    case Status::ParseFinished:
    case Status::ParseFinishFailed:
        break;
    default:
        mStatus = Status::Parsed;
        return false;
    }

    auto* resource = mResource;
    if (!resource) {
        mStatus = Status::Parsed;
        return false;
    }

    if (auto* ksys_resource = sead::DynamicCast<ksys::res::Resource>(resource)) {
        mStatus = Status::ResourceDestroying;
        if (!ksys_resource->release()) {
            mStatus = Status::ResourceDestroyPending;
            stubbedLogFunction();
            return false;
        }
    }

    mCounter.storeNonAtomic(0);
    mEvent.resetSignal();
    mStatus = Status::Parsed;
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

    if (mStatus == Status::Unloaded)
        return false;

    if (returnFalse())
        stubbedLogFunction();

    if (mFileDevice) {
        mFileDevice->~FileDevice();
        mFileDevice = nullptr;
    }

    switch (mStatus) {
    case Status::Parsing:
    case Status::FinishingParse:
        mEvent.wait();
        [[fallthrough]];

    case Status::ParseFinished:
    case Status::ParseFinishFailed:
        if (!destroyResource()) {
            if (returnFalse())
                stubbedLogFunction();
            return false;
        }
        [[fallthrough]];

    case Status::Parsed:
    case Status::ParseFailed:
        if (mStatus == Status::Parsed || mStatus == Status::ParseFailed) {
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::Finalizing;
                if (!resource->finalize())
                    mStatus = Status::FinalizeFailed;
                mCounter.storeNonAtomic(0);
                mEvent.resetSignal();
            }
        }
        mStatus = Status::Loaded;
        if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
            mStatus = Status::Destroying;
            resource->onDestroy();
        }
        mStatus = Status::Idle;
        break;

    case Status::ResourceDestroyPending:
        if (returnFalse())
            stubbedLogFunction();
        if (destroyResource())
            break;
        if (returnFalse())
            stubbedLogFunction();
        return false;

    case Status::Loading:
        mTask1.removeFromQueue();
        mArchiveRes = nullptr;
        mArchiveResHandle.requestUnload();
        if (mTask1.getStatus() != Task::Status::RemovedFromQueue &&
            (mStatus.value() & ~1) == Status::Loaded) {
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::Destroying;
                resource->onDestroy();
            }
        }
        mStatus = Status::Idle;
        break;

    case Status::Loaded:
    case Status::LoadFailed:
        if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
            mStatus = Status::Destroying;
            resource->onDestroy();
        }
        mStatus = Status::Idle;
        break;

    default:
        break;
    }

    mStatus = Status::Unloaded;

    if (mHeap) {
        mTask2.removeFromQueue();

        if (mStatusFlags.isOn(StatusFlag::ArenaSizeAdded)) {
            mArena1->addSize(-(mHeap ? mHeap->getSize() : 0));
            mStatusFlags.reset(StatusFlag::ArenaSizeAdded);
        }

        if (mStatus == Status::Unloaded && mResource) {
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

    if (mStatusFlags.isOn(StatusFlag::ArenaSize2Added)) {
        mArena1->addSize2(-(mHeap ? mHeap->getSize() : 0));
        mStatusFlags.reset(StatusFlag::ArenaSize2Added);
    }

    if (returnFalse())
        stubbedLogFunction();

    if (mStatusFlags.isOn(StatusFlag::DeferredUnload)) {
        switch (mStatus) {
        case Status::Idle:
            if (mTask1.getStatus() != Task::Status::RemovedFromQueue)
                break;
            stubbedLogFunction();
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            if (returnFalse())
                stubbedLogFunction();
            break;

        case Status::ResourceDestroyPending:
            if (returnFalse())
                stubbedLogFunction();
            if (destroyResource())
                break;
            if (returnFalse())
                stubbedLogFunction();
            return false;

        case Status::LoadFailed:
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::Destroying;
                resource->onDestroy();
            }
            mStatus = Status::Idle;
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            if (returnFalse())
                stubbedLogFunction();
            break;

        case Status::Parsing:
            mEvent.wait();
            if (mStatus == Status::ParseFinished) {
                if (destroyResource())
                    break;
                if (returnFalse())
                    stubbedLogFunction();
                return false;
            }
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            if (mStatus != Status::ParseFinishFailed) {
                mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
                if (returnFalse())
                    stubbedLogFunction();
                break;
            }
            [[fallthrough]];

        case Status::ParseFinishFailed:
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            if (!destroyResource()) {
                if (returnFalse())
                    stubbedLogFunction();
                return false;
            }
            [[fallthrough]];

        case Status::ParseFailed:
            mStatusFlags.reset(StatusFlag::DeferredUnload);
            if (mStatus == Status::Parsed || mStatus == Status::ParseFailed) {
                if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                    mStatus = Status::Finalizing;
                    if (!resource->finalize())
                        mStatus = Status::FinalizeFailed;
                    mCounter.storeNonAtomic(0);
                    mEvent.resetSignal();
                }
            }
            mStatus = Status::Loaded;
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::Destroying;
                resource->onDestroy();
            }
            mStatus = Status::Idle;
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            if (returnFalse())
                stubbedLogFunction();
            break;

        case Status::FinishingParse:
            mEvent.wait();
            if (mStatus == Status::ParseFinishFailed) {
                mStatusFlags.reset(StatusFlag::DeferredUnload);
                if (!destroyResource()) {
                    if (returnFalse())
                        stubbedLogFunction();
                    return false;
                }
                if (mStatus == Status::Parsed || mStatus == Status::ParseFailed) {
                    if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                        mStatus = Status::Finalizing;
                        if (!resource->finalize())
                            mStatus = Status::FinalizeFailed;
                        mCounter.storeNonAtomic(0);
                        mEvent.resetSignal();
                    }
                }
                mStatus = Status::Loaded;
                if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                    mStatus = Status::Destroying;
                    resource->onDestroy();
                }
                mStatus = Status::Idle;
                mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
                if (returnFalse())
                    stubbedLogFunction();
                break;
            }
            if (mStatus != Status::ParseFinished)
                break;
            if (destroyResource())
                break;
            if (returnFalse())
                stubbedLogFunction();
            return false;

        case Status::ParseFinished:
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
        case Status::Parsing:
        case Status::FinishingParse:
            mEvent.wait();
            [[fallthrough]];

        case Status::ResourceDestroyPending:
        case Status::ParseFinished:
        case Status::ParseFinishFailed:
            if (mStatus == Status::ResourceDestroyPending && returnFalse())
                stubbedLogFunction();
            if (!destroyResource()) {
                if (returnFalse())
                    stubbedLogFunction();
                return false;
            }
            [[fallthrough]];

        case Status::Parsed:
        case Status::ParseFailed:
            if (mStatus == Status::Parsed || mStatus == Status::ParseFailed) {
                if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                    mStatus = Status::Finalizing;
                    if (!resource->finalize())
                        mStatus = Status::FinalizeFailed;
                    mCounter.storeNonAtomic(0);
                    mEvent.resetSignal();
                }
            }
            mStatus = Status::Loaded;
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::Destroying;
                resource->onDestroy();
            }
            mStatus = Status::Idle;
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            break;

        case Status::Loading:
            mTask1.removeFromQueue();
            mArchiveRes = nullptr;
            mArchiveResHandle.requestUnload();
            if (mTask1.getStatus() != Task::Status::RemovedFromQueue &&
                (mStatus.value() & ~1) == Status::Loaded) {
                if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                    mStatus = Status::Destroying;
                    resource->onDestroy();
                }
            }
            mStatus = Status::Idle;
            mStatusFlags.set(StatusFlag::NeedToIncrementRefCount);
            break;

        case Status::Loaded:
        case Status::LoadFailed:
            if (auto* resource = sead::DynamicCast<res::Resource>(mResource)) {
                mStatus = Status::Destroying;
                resource->onDestroy();
            }
            mStatus = Status::Idle;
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
        mStatusFlags.set(StatusFlag::CacheClearRequested);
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

    if (mStatusFlags.isOn(StatusFlag::RefCountReserved) && mRefCount == 1) {
        if (ResourceMgrTask::instance()->isFinalizing() &&
            mStatusFlags.isOn(StatusFlag::RefCountReserved)) {
            mRefCount.decrement();
            mStatusFlags.reset(StatusFlag::RefCountReserved);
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
            case Status::LoadFailed:
            case Status::ParseFailed:
            case Status::ParseFinishFailed:
                erase_cache();
                break;
            case Status::Parsing:
            case Status::FinishingParse:
                mEvent.wait();
                if (mStatus == Status::ParseFinishFailed)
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

    if (unit->getStatus() != ResourceUnit::Status::ResourceDestroyPending) {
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
            req.mLaneId = u8(ResourceMgrTask::LaneId::Lane9);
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
