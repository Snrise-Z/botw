#include "KingSystem/Resource/resResourceMgrTask.h"
#include <cstring>
#include <filedevice/seadFileDeviceMgr.h>
#include <framework/seadHeapPolicies.h>
#include <framework/seadTaskID.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeapMgr.h>
#include <math/seadMathCalcCommon.h>
#include <mc/seadCoreInfo.h>
#include <resource/seadArchiveRes.h>
#include <resource/seadResourceMgr.h>
#include <resource/seadSZSDecompressor.h>
#include <thread/seadDelegateThread.h>
#include <thread/seadThread.h>
#include <thread/seadThreadUtil.h>
#include "KingSystem/Framework/frmRootTaskParam.h"
#include "KingSystem/Framework/frmWorkerSupportThreadMgr.h"
#include "KingSystem/Resource/resArchiveFileDevice.h"
#include "KingSystem/Resource/resArchiveWork.h"
#include "KingSystem/Resource/resCache.h"
#include "KingSystem/Resource/resCompactedHeap.h"
#include "KingSystem/Resource/resEntryFactory.h"
#include "KingSystem/Resource/resFilePathContainer.h"
#include "KingSystem/Resource/resMemoryTask.h"
#include "KingSystem/Resource/resModelResourceEntryPool.h"
#include "KingSystem/Resource/resOffsetReadFileDevice.h"
#include "KingSystem/Resource/resResourceBinder.h"
#include "KingSystem/Resource/resSystem.h"
#include "KingSystem/Resource/resTextureHandleList.h"
#include "KingSystem/Resource/resTextureHandleMgr.h"
#include "KingSystem/Resource/resUnitCallback.h"
#include "KingSystem/System/GameConfig.h"
#include "KingSystem/System/OverlayArenaSystem.h"
#include "KingSystem/System/Patrol.h"
#include "KingSystem/System/PlayReportMgr.h"
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Utils/SafeDelete.h"
#include "KingSystem/Utils/Thread/GameTaskThread.h"
#include "KingSystem/Utils/Thread/TaskMgr.h"
#include "KingSystem/Utils/Thread/TaskQueueBase.h"
#include "KingSystem/Utils/Thread/TaskQueueLock.h"
#include "KingSystem/Utils/Thread/TaskThread.h"

namespace ksys::res {

namespace {
class ClearCachesTaskData : public TaskData {
    SEAD_RTTI_OVERRIDE(ClearCachesTaskData, TaskData)
public:
    virtual ~ClearCachesTaskData() = default;

    bool mDeleteImmediately;
    s32 mCount;
    sead::SafeString mStr;
};
KSYS_CHECK_SIZE_NX150(ClearCachesTaskData, 0x20);
}  // namespace

// Not decompiled yet; the helper is declared in resSystem.h.

void ResourceMgrTask::setInstance(ResourceMgrTask* task) {
    if (!sInstance) {
        sInstance = task;
        task->mInstancePtrClearer.mClearOnDestruction = true;
    }
}

ResourceMgrTask::ResourceMgrTask(const sead::TaskConstructArg& arg)
    : sead::CalculateTask(arg, "res::ResourceMgrTask"),
      mSzsDecompressorCS(arg.heap_array->getPrimaryHeap()),
      mCounter(arg.heap_array->getPrimaryHeap()), mTask(arg.heap_array->getPrimaryHeap()) {
    mArenas.initOffset(OverlayArena::getListNodeOffset());
    mUnits.initOffset(ResourceUnit::getResMgrUnitListNodeOffset());
    mTexUnits.initOffset(0x188);  // TODO: replace this with a "get offset" call
    mSystemCalcFn.bind(this, &ResourceMgrTask::callSystemCalc_);
    mFileDevicePrefixes.initOffset(FileDevicePrefix::getListNodeOffset());
}

ResourceMgrTask::~ResourceMgrTask() {
    util::safeDelete(mTexHandleList);
    util::safeDelete(mTexHandleMgr);
    util::safeDeleteThread(mCompactionThread);

    if (mCompactedHeapMip0) {
        mCompactedHeapMip0->destroy();
        util::safeDeleteArray(mCompactedHeapMip0Buffer);
    }

    if (mCompactedHeapMain) {
        mCompactedHeapMain->destroy();
        util::safeDeleteArray(mCompactedHeapMainBuffer);
        mCompactedHeapMainSeadHeap->destroy();
    }

    util::safeDeleteArray(mCompactedHeapMainBuffer2);
    util::safeDelete(mOffsetReadBuf);
    mExtensions2.freeBuffer();
    mExtensions1.freeBuffer();

    util::safeDeleteThread(mMovableMemoryThread);
    util::safeDeleteThread(mResourceMemoryThread);
    util::safeDeleteThread(mResourceControlThread);
    util::safeDeleteThread(mResourceLoadingThread);
    util::safeDelete(mTask3);
    util::safeDelete(mTask2);
    util::safeDelete(mTask1);
    util::safeDelete(mControlTask);

    if (mResourceMemoryTaskMgr) {
        mResourceMemoryTaskMgr->finalize();
        util::safeDelete(mResourceMemoryTaskMgr);
    }

    if (mResourceControlTaskMgr) {
        mResourceControlTaskMgr->finalize();
        util::safeDelete(mResourceControlTaskMgr);
    }

    util::safeDelete(mEntryFactoryBase);

    mResSystemHeap->destroy();
}

// NON_MATCHING: the register allocation and the instruction scheduling differ throughout (many
// values are held in different registers and the arena and heap setup is interleaved differently),
// and two calls differ: the resource extension lists are sorted with sead::PtrArrayImpl::sort while
// the original calls its own sead::PtrArray_SafeString::sort instantiation (same algorithm, the
// symbol differs because our sead's ObjArray::sort is not implemented as a SafeString-specific
// template). The control flow and the exact sequence of calls are identical.
void ResourceMgrTask::prepare() {
    stubbedLogFunction();

    auto* param = sead::DynamicCast<frm::RootTaskParam>(mParameter);
    if (!param) {
        stubbedLogFunction();
        adjustHeapAll();
        return;
    }

    mFlags.change(Flag::BootFlag, param->boot_flag);
    mMip0HeapSize = param->mip0_heap_size;

    {
        OverlayArena::InitArg arg;
        arg.set_flag_8 = true;
        arg.size = param->resource_arena_size_s;
        arg.min_free_percentage = 5.0f;
        arg.heap = mHeapArray.getPrimaryHeap();
        arg.name = "ForResourceS";
        mArenaForResourceS.init(arg);
    }

    {
        OverlayArena::InitArg arg;
        arg.set_flag_8 = true;
        arg.size = param->resource_arena_size_l;
        arg.min_free_percentage = 5.0f;
        arg.heap = mHeapArray.getPrimaryHeap();
        arg.name = "ForResourceL";
        mArenaForResourceL.init(arg);
    }

    if (OverlayArenaSystem::instance()->getArena())
        insertOverlayArena(OverlayArenaSystem::instance()->getArena());
    if (OverlayArenaSystem::instance()->getTeraSzsWorkArena())
        insertOverlayArena(OverlayArenaSystem::instance()->getTeraSzsWorkArena());
    if (OverlayArenaSystem::instance()->getAudioArena())
        insertOverlayArena(OverlayArenaSystem::instance()->getAudioArena());
    if (OverlayArenaSystem::instance()->getUnknownArena())
        insertOverlayArena(OverlayArenaSystem::instance()->getUnknownArena());

    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();

    mResSystemHeap =
        sead::ExpHeap::tryCreate(0, "res::System", mHeapArray.getPrimaryHeap(), 8,
                                 sead::Heap::HeapDirection::cHeapDirection_Forward, false);

    mThreadIds.clear();
    for (s32 i = 0; i < param->thread_ids.size(); ++i)
        mThreadIds.pushBack(*param->thread_ids[i]);

    mExtensions1.allocBuffer(param->res_extensions2.size(), mResSystemHeap);
    for (s32 i = 0; i < param->res_extensions2.size(); ++i)
        mExtensions1.pushBack(param->res_extensions2[i]);
    mExtensions1.sort();

    mDefaultCacheIdx = param->default_cache_idx;

    mExtensions2.allocBuffer(param->res_extensions1.size(), mResSystemHeap);
    for (s32 i = 0; i < param->res_extensions1.size(); ++i)
        mExtensions2.pushBack(param->res_extensions1[i]);
    mExtensions2.sort();

    mResourceLoadingThread = makeResourceLoadingThread(mResSystemHeap, param->use_game_task_thread);
    mResourceLoadingThread->setAffinity(sead::CoreIdMask(sead::CoreId::cSub2));
    {
        TaskThread::InitArg arg{};
        arg.num_lanes = 3;
        arg.heap = mResSystemHeap;
        mResourceLoadingThread->init(arg);
    }
    mResourceLoadingThread->start();

    mResourceControlThread = new (mResSystemHeap) GameTaskThread(
        "Resource Control", mResSystemHeap, sead::ThreadUtil::ConvertPrioritySeadToPlatform(20),
        sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0x14000, 32);
    {
        TaskThread::InitArg arg{};
        arg.num_lanes = 7;
        arg.heap = mResSystemHeap;
        mResourceControlThread->init(arg);
    }
    mResourceControlThread->setAffinity(sead::CoreIdMask(sead::CoreId::cSub1));
    mResourceControlThread->start();

    mResourceMemoryThread = new (mResSystemHeap) GameTaskThread(
        "Resource Memory", mResSystemHeap, sead::ThreadUtil::ConvertPrioritySeadToPlatform(20),
        sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0x14000, 32);
    {
        TaskThread::InitArg arg{};
        arg.num_lanes = 11;
        arg.batch_size = 1;
        arg.heap = mResSystemHeap;
        mResourceMemoryThread->init(arg);
    }
    mResourceMemoryThread->setAffinity(sead::CoreIdMask(sead::CoreId::cSub1));
    mResourceMemoryThread->start();

    mMovableMemoryThread = new (mResSystemHeap) GameTaskThread(
        "MovableMemory", mResSystemHeap, sead::ThreadUtil::ConvertPrioritySeadToPlatform(20),
        sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0xa000, 32);
    {
        TaskThread::InitArg arg{};
        arg.num_lanes = 9;
        arg.batch_size = 1;
        arg.heap = mResSystemHeap;
        mMovableMemoryThread->init(arg);
    }
    mMovableMemoryThread->setAffinity(sead::CoreIdMask(sead::CoreId::cSub1));
    mMovableMemoryThread->start();

    if (!mUnitPool.init())
        return;

    mResourceControlTaskMgr = new (mResSystemHeap) TaskMgr(mResSystemHeap);
    mResourceControlTaskMgr->initAndCheckType<ControlTask>(1000, mResSystemHeap);

    mResourceMemoryTaskMgr = new (mResSystemHeap) TaskMgr(mResSystemHeap);
    mResourceMemoryTaskMgr->initAndCheckType<MemoryTask>(10, mResSystemHeap);

    mControlTask = new (mResSystemHeap) ControlTask(mResSystemHeap);
    mControlTask->setDelegate(TaskDelegateSetter());

    mTask1 = new (mResSystemHeap) Task(mResSystemHeap);
    mTask1->setDelegate(TaskDelegateSetter(&mCalcFn));

    mTask2 = new (mResSystemHeap) Task(mResSystemHeap);
    mTask2->setDelegate(TaskDelegateSetter());

    mTask3 = new (mResSystemHeap) Task(mResSystemHeap);
    mTask3->setDelegate(TaskDelegateSetter());

    mUnitInitLoadFn.fn.setFunction(&ResourceBinder::callReadFilePathAndMakeHeapAndMaybePrepareLoad);
    mUnitInitLoadFn.cb.setFunction(&triggerPrepareLoadInvokerOnLoadingThread);
    mUnitPrepareLoadFn.setFunction(&ResourceBinder::callPrepareLoad);
    mUnitAdjustHeapFn.setFunction(&callHeapAdjust);
    mUnitUnloadForSyncFn.fn.setFunction(&ResourceBinder::callE);
    mUnitUnloadForSyncFn.cb.setFunction(&memory::unload);
    mUnitUnloadFn.fn.setFunction(&ResourceBinder::callUnload);
    mUnitUnloadFn.cb.setFunction(&memory::clearCacheAndDeleteUnitAndUnload);
    mUnitClearCacheForSyncFn.fn.setFunction(&ResourceBinder::callClearCacheForSync);
    mUnitClearCacheForSyncFn.cb.setFunction(&memory::clearCache);
    mUnitClearCacheFn.fn.setFunction(&ResourceBinder::callClearCacheUnloadDestroyDev);
    mUnitClearCacheFn.cb.setFunction(&callUnitClearCache2);
    mUnitDeleteFn.setFunction(&ResourceBinder::callDeleteUnit);

    mClearAllCachesFn.bind(this, &ResourceMgrTask::clearAllCachesInvoker);
    mClearCachesFn.bind(this, &ResourceMgrTask::doClearCaches);
    mDefragAllMemoryMgrFn.bind(this, &ResourceMgrTask::defragMemory_readResDataInLargeBuf);
    mLoadFn.bind(this, &ResourceMgrTask::doLoadOnThread);
    mLoadCb.bind(this, &ResourceMgrTask::callCacheLoad2);
    mLoadTaskRemoveCb.bind(this, &ResourceMgrTask::loadTaskRemoveCb);
    mCalcFn.bind(this, &ResourceMgrTask::calc_);
    mCalcArenaHeapSizeFn.bind(this, &ResourceMgrTask::calculateOverlayArenaHeapSizeStuff);

    s32 num_caches = param->res_extensions2.size();
    if (num_caches == 0)
        num_caches = 1;
    mCaches.allocBuffer(num_caches, mResSystemHeap);
    for (s32 i = 0; i < num_caches; ++i) {
        auto* cache = new (mResSystemHeap) Cache();
        cache->init();
        mCaches[i] = cache;
    }

    mEntryFactoryBase = new (mResSystemHeap) EntryFactory<Resource>();

    {
        auto lock = sead::makeScopedLock(mFactoryCS);
        mDefaultEntryFactory =
            static_cast<EntryFactoryBase*>(sead::ResourceMgr::instance()->findFactory(""));
    }

    mSeadMainFileDevice = sead::FileDeviceMgr::instance()->getMainFileDevice();
    mOffsetReadFileDevice = new (mResSystemHeap) OffsetReadFileDevice(mResSystemHeap);
    sead::FileDeviceMgr::instance()->mount(mOffsetReadFileDevice, "OffsetRead");
    mOffsetReadBuf = new (mResSystemHeap, 0x20) u8[0x10];
    mResSystemHeap->adjust();
    stubbedLogFunction();

    mCompactedHeapMainSeadHeap =
        sead::ExpHeap::create(0, "CompactedHeap(Main)", mHeapArray.getPrimaryHeap(), 8,
                              sead::Heap::HeapDirection::cHeapDirection_Forward, false);
    mCompactedHeapMainBuffer =
        new (mCompactedHeapMainSeadHeap, 8) u8[0x5dd0 + param->main_heap_size_extra];
    mCompactedHeapMain = CompactedHeap::create("Main", mCompactedHeapMainBuffer,
                                               0x5dd0 + param->main_heap_size_extra, 0x1e);
    mCompactedHeapMainBuffer2 = new (mCompactedHeapMainSeadHeap, 8) u8[0x1e01000];
    mCompactedHeapMain->setBuffer(mCompactedHeapMainBuffer2, 0x1e00000);
    mCompactedHeapMainSeadHeap->adjust();

    sead::Heap* const movable_heap = OverlayArenaSystem::instance()->getMovableMemoryHeap();
    mCompactedHeapMip0Buffer = new (movable_heap, 8) u8[mMip0HeapSize - 0x2000];
    mCompactedHeapMip0 =
        CompactedHeap::create("Mip0", mCompactedHeapMip0Buffer, mMip0HeapSize - 0x2000, 0x1e);
    stubbedLogFunction();

    mCounter.setData(CounterBase::Data(mCompactedHeapMip0));
    mCounter.setFlag();
    movable_heap->adjust();

    mCompactionThreadFn =
        sead::Delegate2<ResourceMgrTask, sead::Thread*, sead::MessageQueue::Element>(
            this, &ResourceMgrTask::compactionThreadFunc);
    mCompactionThread = new (mHeapArray.getPrimaryHeap()) sead::DelegateThread(
        "res::Compaction", mCompactionThreadFn.getDelegate(), mHeapArray.getPrimaryHeap(),
        sead::ThreadUtil::ConvertPrioritySeadToPlatform(20),
        sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0x4000, 32);
    mCompactionThread->setAffinity(sead::CoreIdMask(sead::CoreId::cSub1));
    mCompactionThread->start();
    mCompactionThread->sendMessage(1, sead::MessageQueue::BlockType::NonBlocking);

    mTexHandleMgr = new (mHeapArray.getPrimaryHeap()) TextureHandleMgr();
    {
        TextureHandleMgr::InitArg arg;
        arg.heap = mHeapArray.getPrimaryHeap();
        arg.compacted_heap = mCompactedHeapMain;
        arg.counter = &mCounter;
        arg.movable_memory_thread = mMovableMemoryThread;
        arg.capacity = 5000;
        arg.root_data1 = param->root_data1;
        arg.root_data2 = param->root_data2;
        arg.instance_ptr_clearer = &mInstancePtrClearer;
        if (!mTexHandleMgr->init(arg))
            stubbedLogFunction();
    }

    mTexHandleList =
        new (mHeapArray.getPrimaryHeap()) TextureHandleList(mHeapArray.getPrimaryHeap());
    {
        TextureHandleList::InitArg arg;
        arg.heap = mHeapArray.getPrimaryHeap();
        if (!mTexHandleList->init(arg))
            stubbedLogFunction();
    }

    {
        ResourceInfoContainer::InitArg arg;
        arg.heap = mHeapArray.getPrimaryHeap();
        if (!mResourceInfoContainer.loadResourceSizeTable(arg))
            stubbedLogFunction();
    }

    {
        ModelResourceEntryPool::InitArg arg{1500, mHeapArray.getPrimaryHeap()};
        initModelResourceEntryPool(arg);
    }
    mHeapArray.getPrimaryHeap()->adjust();

    if (util::getDebugHeap()) {
        mTask.setDelegate(TaskDelegateSetter());
        mTickTime.setNow();
    }

    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    stubbedLogFunction();
    util::getDebugHeap();
}

void ResourceMgrTask::insertOverlayArena(OverlayArena* arena) {
    auto lock = sead::makeScopedLock(mArenasCS);
    if (!mArenas.isNodeLinked(arena)) {
        mArenas.pushBack(arena);
        stubbedLogFunction();
    }
}

TaskThread* ResourceMgrTask::makeResourceLoadingThread(sead::Heap* heap,
                                                       bool use_game_task_thread) {
    if (use_game_task_thread) {
        return new (heap) GameTaskThread(
            "Resource Loading", heap, sead::ThreadUtil::ConvertPrioritySeadToPlatform(19),
            sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0xfa000, 32);
    }

    return new (heap)
        TaskThread("Resource Loading", heap, sead::ThreadUtil::ConvertPrioritySeadToPlatform(19),
                   sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0xa000, 32);
}

void ResourceMgrTask::clearAllCaches(OverlayArena* arena) {
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane5));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane4));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane3));

    MemoryTaskRequest req;
    req.mLaneId = u8(LaneId::Lane9);
    req.mHasHandle = true;
    req.mSynchronous = false;
    req.mThread = mResourceMemoryThread;
    req.mDelegate = &mClearAllCachesFn;
    req.mName = "ClearAllCaches";
    req.mDeleteImmediately = false;
    req.mCount = -1;
    req.mHeapName = arena->getHeap()->getName();

    TaskMgrRequest task_mgr_request;
    task_mgr_request.request = &req;
    mResourceMemoryTaskMgr->submitRequest(task_mgr_request);
}

void ResourceMgrTask::requestClearAllCachesAndTexHandleCache() {
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane5));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane4));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane3));

    MemoryTaskRequest req;
    req.mLaneId = u8(LaneId::Lane9);
    req.mHasHandle = true;
    req.mSynchronous = true;
    req.mThread = mResourceMemoryThread;
    req.mDelegate = &mClearAllCachesFn;
    req.mName = "ClearAllCaches";
    req.mDeleteImmediately = false;
    req.mCount = -1;

    TaskMgrRequest task_mgr_request;
    task_mgr_request.request = &req;
    mResourceMemoryTaskMgr->submitRequest(task_mgr_request);

    mTexHandleMgr->clearAllCache();
}

void ResourceMgrTask::requestClearAllCaches() {
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane5));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane4));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane3));

    MemoryTaskRequest req;
    req.mLaneId = u8(LaneId::Lane9);
    req.mHasHandle = true;
    req.mSynchronous = true;
    req.mThread = mResourceMemoryThread;
    req.mDelegate = &mClearAllCachesFn;
    req.mName = "ClearAllCaches";
    req.mDeleteImmediately = false;
    req.mCount = -1;

    TaskMgrRequest task_mgr_request;
    task_mgr_request.request = &req;
    mResourceMemoryTaskMgr->submitRequest(task_mgr_request);
}

void ResourceMgrTask::requestClearAllCachesForSync() {
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane5));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane4));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane3));

    MemoryTaskRequest req;
    req.mLaneId = u8(LaneId::Lane9);
    req.mHasHandle = true;
    req.mSynchronous = false;
    req.mThread = mResourceMemoryThread;
    req.mDelegate = &mClearAllCachesFn;
    req.mName = "ClearAllCaches";
    req.mDeleteImmediately = false;
    req.mCount = -1;

    TaskMgrRequest task_mgr_request;
    task_mgr_request.request = &req;
    mResourceMemoryTaskMgr->submitRequest(task_mgr_request);
}

bool ResourceMgrTask::isDefragDone() const {
    return mTask2->getStatus() == Task::Status::PostFinishCallback;
}

f32 ResourceMgrTask::getDefragProgress() const {
    auto lock = sead::makeScopedLock(mArenasCS);
    if (mDefragTotalUnitCount == -1)
        return 0;
    return f32(mDefragDoneUnitCount) / f32(mDefragTotalUnitCount);
}

void ResourceMgrTask::registerFactory(sead::ResourceFactory* factory,
                                      const sead::SafeString& name) {
    auto lock = sead::makeScopedLock(mFactoryCS);
    sead::ResourceMgr::instance()->registerFactory(factory, name);
}

void ResourceMgrTask::unregisterFactory(sead::ResourceFactory* factory) {
    auto lock = sead::makeScopedLock(mFactoryCS);
    sead::ResourceMgr::instance()->unregisterFactory(factory);
}

// NON_MATCHING: codegen only. The stack slots assigned to the local strings and the token
// iterator differ, and the original hoists the token-end length computation out of the loop
// whereas this build recomputes it in the loop condition; the calls, control flow and result are
// equivalent.
s32 ResourceMgrTask::getCacheIdx(const sead::SafeString& path) const {
    sead::FixedSafeString<128> extension;
    sead::FixedStringBuilder<128> builder;
    builder.copy(path.cstr());
    if (!getResourceExtension(extension, builder)) {
        const s32 idx = mExtensions1.binarySearch(&path);
        if (idx != -1)
            return idx;

        stubbedLogFunction();
        return mDefaultCacheIdx;
    }

    const sead::SafeString delimiters = ".";
    for (auto it = extension.tokenBegin(delimiters); it != extension.tokenEnd(delimiters); ++it) {
        const sead::SafeString part = extension.getPart(it);
        const s32 idx = mExtensions1.binarySearch(&part);
        if (idx != -1)
            return idx;
    }

    return mDefaultCacheIdx;
}

void ResourceMgrTask::cancelTasks() {
    stubbedLogFunction();
    stubbedLogFunction();
    mMovableMemoryThread->cancelTasks(u8(LaneId::Lane1));
    mMovableMemoryThread->cancelTasks(u8(LaneId::Lane0));
    mMovableMemoryThread->cancelTasks(u8(LaneId::Lane3));
    mMovableMemoryThread->cancelTasks(u8(LaneId::Lane4));

    stubbedLogFunction();
    stubbedLogFunction();
    mResourceControlThread->cancelTasks(u8(LaneId::Lane0));
    mResourceControlThread->cancelTasks(u8(LaneId::Lane1));
    mResourceControlThread->cancelTasks(u8(LaneId::Lane2));

    stubbedLogFunction();
    stubbedLogFunction();
    mResourceMemoryThread->cancelTasks(u8(LaneId::Lane1));
    mResourceMemoryThread->cancelTasks(u8(LaneId::Lane2));
    mResourceMemoryThread->cancelTasks(u8(LaneId::Lane3));
    mResourceMemoryThread->cancelTasks(u8(LaneId::Lane4));
    mResourceMemoryThread->cancelTasks(u8(LaneId::Lane5));
    mResourceMemoryThread->cancelTasks(u8(LaneId::Lane6));

    stubbedLogFunction();
    stubbedLogFunction();
    mResourceLoadingThread->cancelTasks(u8(LaneId::Lane0));
    mResourceLoadingThread->cancelTasks(u8(LaneId::Lane1));
    mResourceLoadingThread->cancelTasks(u8(LaneId::Lane2));

    stubbedLogFunction();
    stubbedLogFunction();
}

void ResourceMgrTask::waitForTaskQueuesToEmpty() {
    if (mResourceControlThread->isPaused() || mResourceMemoryThread->isPaused() ||
        mResourceLoadingThread->isPaused()) {
        return;
    }

    mResourceControlThread->waitForQueueToEmpty();
    mResourceMemoryThread->waitForQueueToEmpty();
    mResourceLoadingThread->waitForQueueToEmpty();
}

s32 ResourceMgrTask::getNumActiveTasksOnResLoadingThread() const {
    return mResourceLoadingThread->getNumActiveTasks();
}

OffsetReadFileDevice* ResourceMgrTask::getOffsetReadFileDevice() const {
    return mOffsetReadFileDevice;
}

sead::ArchiveFileDevice* ResourceMgrTask::getArchiveFileDev1() {
    return &mArchiveFileDev1;
}

// NON_MATCHING: the original compares the counter against zero and this code compares it against
// one, which arranges the branchless selection between the set and cleared flag values the other
// way around.
void ResourceMgrTask::updateSyncLoadCount(bool decrement) {
    if (decrement) {
        mSyncLoadCount.decrement();
        static_cast<void>(mSyncLoadCount.load());
    } else {
        mSyncLoadCount.increment();
    }

    mFlags.change(Flag::NoSyncLoadInProgress, mSyncLoadCount <= 0);
}

void ResourceMgrTask::setOutOfMemoryFlag(s32 heap_type) {
    if (heap_type != 0) {
        mFlags.set(Flag::OutOfMemory);
        mFlags.set(Flag::OutOfMemoryOther);
        stubbedLogFunction();
    } else {
        mFlags.set(Flag::OutOfMemorySound);
    }
}

void ResourceMgrTask::resetStarterPacksLoaded() {
    mFlags.reset(Flag::StarterPacksLoaded);
}

bool ResourceMgrTask::isFinalizing() const {
    return mFlags.isOn(Flag::IsFinalizing);
}

void ResourceMgrTask::registerUnit(ResourceUnit* unit) {
    auto lock = sead::makeScopedLock(mUnitsCS);
    mUnits.pushBack(unit);
    if (res::returnFalse())
        stubbedLogFunction();
}

void ResourceMgrTask::deregisterUnit(ResourceUnit* unit) {
    auto lock = sead::makeScopedLock(mUnitsCS);
    if (unit->isLinkedToResourceMgr()) {
        mUnits.erase(unit);
        if (res::returnFalse())
            stubbedLogFunction();
    }
}

void ResourceMgrTask::requestClearCache(ResourceUnit** p_unit, Task* task) {
    if (!p_unit || !*p_unit || !(*p_unit)->isNeedToIncrementRefCountSet()) {
        stubbedLogFunction();
        return;
    }

    if ((*p_unit)->getRefCount() > 0 || (*p_unit)->isUnloaded() ||
        (*p_unit)->isCacheClearRequested())
        return;

    (*p_unit)->setCacheClearRequested();

    {
        ControlTaskRequest req;
        req.mHasHandle = true;
        req.mSynchronous = false;
        req.mLaneId = u8(LaneId::Lane4);
        req.mThread = mResourceControlThread;
        req.mDelegate = &mUnitClearCacheForSyncFn.fn;
        req.mPostRunCallback = &mUnitClearCacheForSyncFn.cb;
        req.mUserData = *p_unit;
        req.mName = "ClearCache";
        if (task)
            task->submitRequest(req);
        else
            (*p_unit)->mTask3.submitRequest(req);
    }
    *p_unit = nullptr;
}

void ResourceMgrTask::requestClearCacheForSync(ResourceUnit** p_unit, bool clear_immediately,
                                               bool delete_immediately) {
    if (!p_unit || !*p_unit || !(*p_unit)->isNeedToIncrementRefCountSet()) {
        goto fail;
    }

    if ((*p_unit)->isUnloaded() || !(*p_unit)->mCache || (*p_unit)->getRefCount() > 0)
        return;

    if ((*p_unit)->isCacheClearRequested()) {
    fail:
        stubbedLogFunction();
        return;
    }

    (*p_unit)->setCacheClearRequested();

    if (clear_immediately) {
        (*p_unit)->removeTask3FromQueue();
        (*p_unit)->clearCacheForSync(true);
        (*p_unit)->clearCache(nullptr);
        static_cast<void>((*p_unit)->getStatus());
        ResourceUnit* ptr = *p_unit;
        if (delete_immediately)
            deleteUnit(ptr, true);
        else
            requestDeleteUnit(&ptr);

    } else {
        ControlTaskRequest req;
        req.mHasHandle = true;
        req.mSynchronous = true;
        req.mLaneId = u8(LaneId::Lane4);
        req.mThread = mResourceControlThread;
        req.mDelegate = &mUnitClearCacheForSyncFn.fn;
        req.mUserData = *p_unit;
        req.mName = "ClearCache(ForSync)";
        (*p_unit)->mTask3.submitRequest(req);
    }
    *p_unit = nullptr;
}

#ifdef MATCHING_HACK_NX_CLANG
[[gnu::noinline]]
#endif
void ResourceMgrTask::deleteUnit(ResourceUnit*& unit, bool sync) {
    if (!unit)
        return;

    const bool immediate = mResourceControlThread->isPaused() || sync;
    if (!immediate && res::returnFalse())
        stubbedLogFunction();

    unit->unloadArchiveRes();

    if (immediate) {
        mUnitPool.freeForSync(unit);
        unit = nullptr;
    } else {
        mUnitPool.free(unit);
        unit = nullptr;
        if (res::returnFalse())
            stubbedLogFunction();
    }
}

void ResourceMgrTask::requestDeleteUnit(ResourceUnit** p_unit) {
    if (!p_unit || !*p_unit) {
        stubbedLogFunction();
        return;
    }

    if (mResourceControlThread->isPaused()) {
        if (res::returnFalse())
            stubbedLogFunction();

        deleteUnit(*p_unit, false);

    } else {
        ControlTaskRequest req;
        req.mHasHandle = false;
        req.mSynchronous = false;
        req.mLaneId = u8(LaneId::Lane5);
        req.mThread = mResourceControlThread;
        req.mDelegate = &mUnitDeleteFn;
        req.mName = "DeleteUnit";
        req.mUserData = *p_unit;
        (*p_unit)->mTask1.submitRequest(req);
    }

    *p_unit = nullptr;
}

bool ResourceMgrTask::canUseSdCard() const {
    return false;
}

bool ResourceMgrTask::isHostPath(const sead::SafeString&) const {
    return false;
}

bool ResourceMgrTask::calc_(void*) {
    if (mCacheControlFlags.testAndClear(CacheControlFlag::ClearAllCachesRequested)) {
        MemoryTaskRequest req;
        req.mLaneId = u8(LaneId::Lane9);
        req.mHasHandle = true;
        req.mSynchronous = true;
        req.mThread = mResourceMemoryThread;
        req.mDelegate = &mClearAllCachesFn;
        req.mName = "ClearAllCaches";
        req.mDeleteImmediately = false;
        req.mCount = -1;

        TaskMgrRequest request;
        request.request = &req;
        mResourceMemoryTaskMgr->submitRequest(request);
        mTexHandleMgr->clearAllCache();
        stubbedLogFunction();
    }
    clearUnits_();
    return true;
}

bool ResourceMgrTask::callSystemCalc_(void* userdata) {
    systemCalc_();
    return true;
}

// NON_MATCHING: codegen only. The substring scan that advances to the next '.' is written with
// SafeString::include and is unrolled differently by the compiler, and the discarded
// extension-separator lookup is scheduled before the branch; every call and the control flow are
// identical.
EntryFactoryBase*
ResourceMgrTask::getFactoryForExtensionAndFallBackToResBase(const sead::SafeString& path) {
    sead::FixedSafeString<256> filename;
    sead::FixedStringBuilder<256> builder;
    builder.copy(path.cstr());
    const bool has_extension = getResourceExtension(filename, builder);
    filename.findIndex(" ");
    if (!has_extension) {
        stubbedLogFunction();
        return mEntryFactoryBase;
    }

    auto lock = sead::makeScopedLock(mFactoryCS);

    const sead::SafeString delimiters = ".";
    const s32 len = filename.calcLength();
    EntryFactoryBase* factory;
    s32 offset = 0;
    const s32 end = len + 1;
    do {
        factory = static_cast<EntryFactoryBase*>(
            sead::ResourceMgr::instance()->findFactory(filename.getPart(offset)));
        if (factory != mDefaultEntryFactory)
            break;

        s32 dot = offset;
        while (dot < len && !delimiters.include(filename.at(dot)))
            ++dot;
        offset = dot + 1;
    } while (offset != end);

    if (factory == mDefaultEntryFactory)
        factory = mEntryFactoryBase;

    return factory;
}

// NON_MATCHING: codegen only. The archive pack fallback test is emitted as nested branches rather
// than a single combined test, and the current-initializer-thread search is a different but
// equivalent pointer loop; every call and the control flow are identical.
void ResourceMgrTask::setSomePropertiesOnArgForLoad(LoadRequest* out, const sead::SafeString& path,
                                                    const ILoadRequest& request) {
    bool is_not_load_request = true;
    if (const auto* load_req = sead::DynamicCast<const LoadRequest>(&request)) {
        static_cast<ILoadRequest&>(*out) = *load_req;
        memcpy(&out->mReserved, &load_req->mReserved, 0x50);
        out->mPath = load_req->mPath;
        is_not_load_request = false;
    } else if (const auto* simple = sead::DynamicCast<const SimpleLoadRequest>(&request)) {
        out->mHasHandle = simple->mHasHandle;
        out->mContext = simple->mContext;
        out->mRequester = simple->mRequester;
        out->mPath = simple->mPath;
        out->mLaneId = simple->mLaneId;
    } else if (const auto* packed = sead::DynamicCast<const SimplePackedLoadRequest>(&request)) {
        out->mHasHandle = packed->mHasHandle;
        out->mContext = packed->mContext;
        out->mRequester = packed->mRequester;
        out->mLaneId = 2;
        out->mEntryFactory = mEntryFactoryBase;
    }

    out->mPath = out->mPath.isEmpty() ? path : out->mPath;

    if (!out->mEntryFactory)
        out->mEntryFactory = getFactoryForExtensionAndFallBackToResBase(out->mPath);

    if (!is_not_load_request && mPackHandle) {
        if (!out->mPackHandle) {
            if (!out->mAocFileDevice) {
                if (!mFlags.isOn(Flag::IsFinalizing))
                    out->mPackHandle = mPackHandle;
                else
                    stubbedLogFunction();
            }
        }
    }

    if (out->mPackHandle) {
        bool failed;
        if (out->mFilePathContainer)
            failed = out->mFilePathContainer->containsPath(out->mPath);
        else
            failed = returnFalse3(out->mPath);

        if (failed) {
            stubbedLogFunction();
            out->mPackHandle = nullptr;
        }
    }

    if (out->mLoadDataAlignment == 0) {
        if (auto* factory = sead::DynamicCast<EntryFactoryBase>(out->mEntryFactory))
            out->mLoadDataAlignment = factory->getLoadDataAlignment();
        else
            out->mLoadDataAlignment = 8;
    }

    bool is_init_thread = false;
    if (mActorCreateInitializerThreads) {
        const auto* thread = sead::ThreadMgr::instance()->getCurrentThread();
        if (mActorCreateInitializerThreads->indexOf(static_cast<const TaskThread*>(thread)) >= 0)
            is_init_thread = mFlags.isOn(Flag::HasActorCreateInitializerThreads);
    }
    out->mReserveRefCount = out->mReserveRefCount && is_init_thread;
}

// NON_MATCHING: codegen only. The local strings and the temporary extension builder are laid out at
// different stack slots and the pack lookup moves a few independent loads across branches; every
// call and the control flow are identical.
Handle::Status ResourceMgrTask::requestLoad(Handle* handle, const sead::SafeString& path,
                                            const ILoadRequest& request) {
    LoadRequest load_req;
    setSomePropertiesOnArgForLoad(&load_req, path, request);

    if (load_req.mPackHandle) {
        sead::SafeString new_path;
        sead::FixedStringBuilder<0x81> builder;
        if (load_req.mLoadCompressed) {
            builder.copy(load_req.mPath.cstr());
            addSExtensionPrefix(builder);
            new_path = builder;
        } else {
            new_path = load_req.mPath;
        }

        auto* pack_res =
            static_cast<sead::ArchiveRes*>(load_req.mPackHandle->getResourceUnchecked());
        if (!pack_res->getFile(new_path) && !pack_res->getFile(load_req.mPath)) {
            if (!load_req.mCanFallBackToNonArchiveLoad) {
                handle->setStatusForResourceMgr_(Handle::Status::LoadFailed);
                handle->parseResource(static_cast<Context*>(load_req.mContext));
                return Handle::Status::LoadFailed;
            }

            stubbedLogFunction();
            if (mPackHandle) {
                stubbedLogFunction();
                sead::FormatFixedSafeString<256> message(
                    "\u2193\u2193\u2193\n\u30d5\u30a1\u30a4\u30eb\u540d : %s\n\u2191\u2191\u2191\n",
                    load_req.mPath.cstr());
            }
            load_req.mPackHandle = nullptr;
        }
    }

    const bool is_simple = sead::DynamicCast<const SimpleLoadRequest>(&request) != nullptr;
    ResourceUnit* pack_unit = nullptr;
    if (const auto* packed = sead::DynamicCast<const SimplePackedLoadRequest>(&request))
        pack_unit = packed->mPack->getUnit();

    ControlTaskRequest req;
    req.mHasHandle = load_req.mHasHandle;
    req.mSynchronous = false;
    req.mLaneId = load_req.mLaneId;
    req.mThread = mResourceControlThread;
    req.mDelegate = &mLoadFn;
    req.mRemoveCallback = &mLoadTaskRemoveCb;
    req.mPostRunCallback = &mLoadCb;
    req.mName = "Load";
    req.mHasResLoadReq = is_simple;
    req.mPackResUnit = pack_unit;
    req.mResHandle = handle;
    req.mResPath = load_req.mPath;
    req.mResLoadReq = load_req;

    TaskMgrRequest mgr_request;
    mgr_request.request = &req;
    mgr_request.handle = &handle->getTaskHandle();
    mResourceControlTaskMgr->submitRequest(mgr_request);

    if (res::returnFalse())
        stubbedLogFunction();

    return Handle::Status::RequestAccepted;
}

void ResourceMgrTask::requestUnload(Handle* handle) {
    ResourceUnit* unit = handle->getUnit();
    if (!unit)
        return;

    unit->detachFromHandle_(handle);

    ControlTaskRequest req;
    req.mLaneId = u8(LaneId::Lane3);
    req.mHasHandle = false;
    req.mSynchronous = false;
    req.mThread = mResourceControlThread;
    req.mDelegate = &mUnitUnloadForSyncFn.fn;
    req.mPostRunCallback = &mUnitUnloadForSyncFn.cb;
    req.mUserData = unit;
    req.mName = "Unload";

    TaskMgrRequest mgr_request;
    mgr_request.request = &req;
    mResourceControlTaskMgr->submitRequest(mgr_request);
}

void ResourceMgrTask::requestUnloadForSync(Handle* handle) {
    ResourceUnit* unit = handle->getUnit();
    if (!unit)
        return;

    if (!isFinalizing()) {
        sead::FormatFixedSafeString<256> message(
            "\u2193\u2193\u2193\n\u30d5\u30a1\u30a4\u30eb\u540d : %s\n\u2191\u2191\u2191\n",
            unit->getPath().cstr());
    }

    unit->detachFromHandle_(handle);

    ControlTaskRequest req;
    req.mLaneId = u8(LaneId::Lane3);
    req.mHasHandle = true;
    req.mSynchronous = true;
    req.mThread = mResourceControlThread;
    req.mDelegate = &mUnitUnloadForSyncFn.fn;
    req.mPostRunCallback = &mUnitUnloadForSyncFn.cb;
    req.mUserData = unit;
    req.mName = "Unload(ForSync)";

    TaskMgrRequest mgr_request;
    mgr_request.request = &req;
    mResourceControlTaskMgr->submitRequest(mgr_request);
}

// NON_MATCHING: codegen only. The search over mThreadIds is emitted as an index loop rather than a
// decrementing pointer loop and a few values live in different registers, but every call, the
// control flow and the returned status are identical.
Handle::Status ResourceMgrTask::requestLoadForSync(Handle* handle, const sead::SafeString& path,
                                                   const ILoadRequest& request) {
    if (res::returnFalse())
        stubbedLogFunction();

    LoadRequest load_req;
    setSomePropertiesOnArgForLoad(&load_req, path, request);
    load_req.mHasHandle = true;

    // A synchronous load issued from one of the threads the root task reserved for its
    // initializers is only allowed while those threads are idle.
    bool is_initializer_thread = false;
    {
        const s32 id = sead::ThreadMgr::instance()->getCurrentThread()->getId();
        for (s32 i = 0; i < mThreadIds.size(); ++i) {
            if (*mThreadIds[i] == id) {
                if (mResourceLoadingThread->isPaused() || mMovableMemoryThread->isPaused()) {
                    handle->setStatusForResourceMgr_(Handle::Status::NoExecute);
                    handle->parseResource(static_cast<Context*>(load_req.mContext));
                    return Handle::Status::NoExecute;
                }

                is_initializer_thread = true;
                break;
            }
        }
    }

    if (load_req.mPackHandle) {
        sead::SafeString new_path;
        sead::FixedStringBuilder<0x81> builder;
        if (load_req.mLoadCompressed) {
            builder.copy(load_req.mPath.cstr());
            addSExtensionPrefix(builder);
            new_path = builder;
        } else {
            new_path = load_req.mPath;
        }

        auto* pack_res =
            static_cast<sead::ArchiveRes*>(load_req.mPackHandle->getResourceUnchecked());
        if (!pack_res->getFile(new_path) && !pack_res->getFile(load_req.mPath)) {
            if (!load_req.mCanFallBackToNonArchiveLoad) {
                handle->setStatusForResourceMgr_(Handle::Status::LoadFailed);
                handle->parseResource(static_cast<Context*>(load_req.mContext));
                return Handle::Status::LoadFailed;
            }

            stubbedLogFunction();
            if (mPackHandle) {
                stubbedLogFunction();
                sead::FormatFixedSafeString<256> message(
                    "\u2193\u2193\u2193\n\u30d5\u30a1\u30a4\u30eb\u540d : %s\n\u2191\u2191\u2191\n",
                    load_req.mPath.cstr());
            }
            load_req.mPackHandle = nullptr;
        }
    }

    const u32 lane_id = is_initializer_thread ? 2 : load_req.mLaneId;

    const bool is_simple = sead::DynamicCast<const SimpleLoadRequest>(&request) != nullptr;
    ResourceUnit* pack_unit = nullptr;
    if (const auto* packed = sead::DynamicCast<const SimplePackedLoadRequest>(&request))
        pack_unit = packed->mPack->getUnit();

    {
        ControlTaskRequest req;
        req.mHasHandle = true;
        req.mSynchronous = true;
        req.mLaneId = lane_id;
        req.mThread = mResourceControlThread;
        req.mDelegate = &mLoadFn;
        req.mRemoveCallback = &mLoadTaskRemoveCb;
        req.mPostRunCallback = &mLoadCb;
        req.mName = "Load(ForSync)";
        req.mHasResLoadReq = is_simple;
        req.mPackResUnit = pack_unit;
        req.mResHandle = handle;
        req.mResPath = load_req.mPath;
        req.mResLoadReq = load_req;
        req.mResLoadReq.mLaneId = lane_id;

        TaskMgrRequest mgr_request;
        mgr_request.task =
            sead::ThreadMgr::instance()->getCurrentThread() == mResourceControlThread ?
                mControlTask :
                nullptr;
        mgr_request.request = &req;
        mgr_request.handle = &handle->getTaskHandle();
        mResourceControlTaskMgr->submitRequest(mgr_request);
    }

    // The original stores the empty strings returned here into fixed strings even though the
    // results are not used afterwards.
    sead::FixedSafeString<32> empty_string = handle->makeEmptyString();
    handle->waitForReady();
    sead::FixedSafeString<32> empty_string2 = handle->makeEmptyString();
    if (!handle->parseResource(static_cast<Context*>(load_req.mContext))) {
        if (handle->getStatus() == Handle::Status::AlreadyLoaded ||
            handle->getStatus() == Handle::Status::LoadedFromCache) {
            stubbedLogFunction();
            handle->requestUnload();
            handle->setStatusForResourceMgr_(Handle::Status::NoExecute);
        } else {
            // The original reads the status once more here even though the result is unused.
            handle->getStatus();
        }
    }

    if (mFlags.isOn(Flag::NoSyncLoadInProgress)) {
        const auto& load_arg = handle->getUnit()->getLoadArg();
        if (is_initializer_thread && handle->getStatus() == Handle::Status::LoadSucceeded &&
            load_arg.device == mSeadMainFileDevice && !isFinalizing()) {
            if (load_req.mPath.findIndex(".bactorpack") == -1) {
                sead::FormatFixedSafeString<256> message(
                    "\n\u2193\u2193\u2193\n\u8981\u6c42\u5b9f\u884c\u8005 : "
                    "%s\n\u30d5\u30a1\u30a4\u30eb\u540d : %s\n\u2191\u2191\u2191\n",
                    load_req.mRequester.cstr(), load_req.mPath.cstr());
            }
        }
    }

    return handle->getStatus();
}

// NON_MATCHING: codegen only. The extension lookup is emitted with a branch rather than a
// conditional select, the early-exit paths duplicate the epilogue, and ResourceUnit::prepareLoad()
// is called without the extra argument register set-up; the unlock guards compare the exact
// archive device, and every call, the control flow and the returned resource are identical.
sead::DirectResource* ResourceMgrTask::load(const DirectLoadArg& arg) {
    if (res::returnFalse())
        stubbedLogFunction();

    LoadRequest load_req;
    setSomePropertiesOnArgForLoad(&load_req, load_req.mPath, arg.req);

    // The shared archive file device is locked while a packed file is resolved; the request's
    // device field doubles as the marker for whether that lock is currently held.
    if (load_req.mPackHandle && !load_req.mAocFileDevice) {
        stubbedLogFunction();
        load_req.mAocFileDevice = &mArchiveFileDev3;
        mCritSection2.lock();
    }

    if (load_req.mPackHandle) {
        sead::SafeString new_path;
        sead::FixedStringBuilder<0x81> builder;
        if (load_req.mLoadCompressed) {
            builder.copy(load_req.mPath.cstr());
            addSExtensionPrefix(builder);
            new_path = builder;
        } else {
            new_path = load_req.mPath;
        }

        auto* pack_res =
            static_cast<sead::ArchiveRes*>(load_req.mPackHandle->getResourceUnchecked());
        if (!pack_res->getFile(new_path) && !pack_res->getFile(load_req.mPath)) {
            if (!load_req.mCanFallBackToNonArchiveLoad) {
                if (load_req.mAocFileDevice == &mArchiveFileDev3)
                    mCritSection2.unlock();
                stubbedLogFunction();
                return nullptr;
            }

            stubbedLogFunction();
            if (mPackHandle) {
                stubbedLogFunction();
                sead::FormatFixedSafeString<256> message(
                    "\u2193\u2193\u2193\n\u30d5\u30a1\u30a4\u30eb\u540d : %s\n\u2191\u2191\u2191\n",
                    load_req.mPath.cstr());
            }
            if (load_req.mAocFileDevice == &mArchiveFileDev3)
                mCritSection2.unlock();
            load_req.mPackHandle = nullptr;
            load_req.mAocFileDevice = nullptr;
        }
    }

    sead::FixedSafeString<0x87> new_path;

    const s32 dot = load_req.mPath.rfindIndex(".");
    if (dot == -1) {
        if (load_req.mAocFileDevice == &mArchiveFileDev3)
            mCritSection2.unlock();
        return nullptr;
    }

    const sead::SafeString extension = load_req.mPath.getPart(dot + 1);

    bool dropped_s = false;
    if (load_req.mLoadCompressed)
        dropped_s = dropSFromExtensionIfNeeded(load_req.mPath, new_path, dot, extension);

    sead::SafeString path = load_req.mPath;
    if (!new_path.isEmpty())
        path = new_path;

    ResourceUnit::InitArg init_arg;
    init_arg.compressed = dropped_s;
    init_arg.defer_unload = load_req.mDeferUnload;
    init_arg.reserve_ref_count = load_req.mReserveRefCount;
    init_arg.heap = arg.heap;
    init_arg.load_req = &load_req;
    init_arg.alloc_size = load_req.mBufferSize;
    init_arg.path = path;
    ResourceUnit unit(init_arg);

    bool ok = unit.readFilePathAndMakeHeapAndPrepareLoadIfArchive(nullptr);
    if (ok && unit.isTask1ActiveOrLoading())
        ok = unit.prepareLoad();

    if (!ok) {
        if (load_req.mAocFileDevice == &mArchiveFileDev3)
            mCritSection2.unlock();
        stubbedLogFunction();
        return nullptr;
    }

    if (!unit.waitForResourceAndParse(static_cast<Context*>(load_req.mContext))) {
        sead::ResourceMgr::instance()->unload(unit.mResource);
        if (load_req.mAocFileDevice == &mArchiveFileDev3)
            mCritSection2.unlock();
        stubbedLogFunction();
        return nullptr;
    }

    if (load_req.mAocFileDevice == &mArchiveFileDev3)
        mCritSection2.unlock();

    if (res::returnFalse())
        stubbedLogFunction();

    return unit.mResource;
}

// NON_MATCHING: codegen only. The backward scan for the extension and the equivalent conditional
// extension pointer are selected with a different comparison; every call and the control flow are
// identical.
void ResourceMgrTask::addSExtensionPrefix(sead::StringBuilder& builder) const {
    const s32 len = builder.getLength();
    if (len < 1)
        return;

    const char* const buffer = builder.cstr();

    s32 dot = len - 1;
    while (dot >= 0 && buffer[dot] != '.')
        --dot;

    const s32 pos = dot + 1;
    if (pos == 0)
        return;

    sead::FixedStringBuilder<32> extension;
    extension.copy(len > pos ? buffer + pos : buffer);

    const sead::SafeStringBase<char> ext = extension;
    if (mExtensions2.binarySearch(&ext) < 0)
        return;

    builder.copyAtWithTerminate(pos, "s", 1);
    builder.copyAtWithTerminate(pos + 1, extension.cstr(), extension.getLength());
}

// NON_MATCHING: codegen only. The length check performed by the substring lookup is folded into
// the string scan, so the empty branch is duplicated for each unrolled step instead of being
// evaluated once after the scan; the calls, control flow and result are identical.
void ResourceMgrTask::dropSFromExtension(sead::StringBuilder& builder) const {
    const s32 len = builder.getLength();
    if (len < 1)
        return;

    const char* const buffer = builder.cstr();

    s32 dot = len - 1;
    while (dot >= 0 && buffer[dot] != '.')
        --dot;

    const s32 pos = dot + 1;
    if (pos == 0)
        return;

    sead::FixedStringBuilder<16> extension;
    extension.append(
        sead::SafeStringBase<char>(len > pos ? buffer + pos : buffer).getPart(1).cstr(), -1);

    const sead::SafeStringBase<char> ext = extension;
    if (mExtensions2.binarySearch(&ext) < 0)
        return;

    builder.copyAtWithTerminate(pos, extension.cstr(), extension.getLength());
}

bool ResourceMgrTask::dropSFromExtensionIfNeeded(const sead::SafeString& path,
                                                 sead::BufferedSafeString& new_path, s32 dot_idx,
                                                 const sead::SafeString& extension) const {
    if (extension == "sbfevfl" || extension == "sbcamanim" || extension == "sbarslist") {
        new_path.copyAtWithTerminate(0, path, dot_idx);
        new_path.appendWithFormat(".%s", &extension.at(1));
        return true;
    }
    return mExtensions2.binarySearch(&extension) != -1;
}

void ResourceMgrTask::unloadSeadResource(sead::Resource* resource) {
    if (res::returnFalse())
        stubbedLogFunction();

    sead::ResourceMgr::instance()->unload(resource);
    stubbedLogFunction();

    if (res::returnFalse())
        stubbedLogFunction();
}

u32 ResourceMgrTask::getResourceSize(const sead::SafeString& name, void* userdata) const {
    if (!userdata)
        return mResourceInfoContainer.getResourceSize(name);

    mFileDevicePrefixesLock.readLock();

    for (const auto& entry : mFileDevicePrefixes) {
        if (entry.getUserData() == userdata) {
            const u32 size = mResourceInfoContainer.getResourceSize(entry.getPrefix(), name);
            if (size == 0 && entry.isFallbackToUnprefixed())
                break;

            mFileDevicePrefixesLock.readUnlock();
            return size;
        }
    }

    mFileDevicePrefixesLock.readUnlock();
    return mResourceInfoContainer.getResourceSize(name);
}

void ResourceMgrTask::registerFileDevicePrefix(FileDevicePrefix& prefix) {
    mFileDevicePrefixesLock.writeLock();
    mFileDevicePrefixes.pushBack(&prefix);
    mFileDevicePrefixesLock.writeUnlock();
}

void ResourceMgrTask::deregisterFileDevicePrefix(FileDevicePrefix& prefix) {
    mFileDevicePrefixesLock.writeLock();
    mFileDevicePrefixes.erase(&prefix);
    mFileDevicePrefixesLock.writeUnlock();
}

void ResourceMgrTask::callStubbedFunctionOnArenas() {
    auto lock = sead::makeScopedLock(mArenasCS);
    for (OverlayArena& arena : mArenas) {
        if (arena.isFlag8Set())
            arena.stubbed();
    }
}

void ResourceMgrTask::updateResourceArenasFlag8() {
    mArenaForResourceS.updateFlag8(false);
    mArenaForResourceL.updateFlag8(false);
}

// NON_MATCHING: branching
sead::Heap* ResourceMgrTask::makeHeapForUnit(const MakeHeapArg& arg) {
    const auto heap_size = arg.heap_size;
    const auto path = arg.path;

    OverlayArena* arena = arg.arena;
    if (!arena) {
        if (heap_size > 0x80000)
            arena = &mArenaForResourceL;
        else
            arena = &mArenaForResourceS;
    }

    sead::Heap* const heap =
        arena->makeDualHeap(heap_size, path, sead::Heap::cHeapDirection_Forward, arg.unit, false);

    if (!heap) {
        static_cast<void>(arena->isFlag10Set());
        *arg.out_arena1 = arena;
        return nullptr;
    }

    if (arg.out_arena2 == nullptr)
        return heap;

    *arg.out_arena1 = arena;
    *arg.out_arena2 = arena;
    return heap;
}

ResourceUnit* ResourceMgrTask::clearCachesAndGetUnit(const GetUnitArg& arg) {
    auto* unit = mUnitPool.tryAlloc();

    if (!unit) {
        TaskQueueLock lock;

        auto* queue = mResourceControlThread->getTaskQueue();
        auto it = queue->activeTasksRobustBegin(&lock);
        const auto end = queue->activeTasksRobustEnd();

        while (it != end && it->getLaneId() >= u8(ResourceMgrTask::LaneId::Lane5)) {
            it->removeFromQueue2();
            it->processOnCurrentThreadDirectly(mResourceControlThread);
            ++it;
        }

        unit = mUnitPool.tryAlloc();
    }

    if (!unit) {
        ClearCachesTaskData data;
        data.mDeleteImmediately = true;
        data.mCount = 100;
        TaskRequest req;
        req.mLaneId = u8(LaneId::Lane8);
        req.mHasHandle = true;
        req.mSynchronous = true;
        req.mThread = mResourceMemoryThread;
        req.mDelegate = &mClearCachesFn;
        req.mUserData = &data;
        req.mName = "ClearCaches";
        mTask3->submitRequest(req);

        unit = mUnitPool.tryAlloc();
    }

    if (!unit) {
        TaskQueueLock lock;

        auto* queue = mResourceControlThread->getTaskQueue();
        auto it = queue->activeTasksRobustBegin(&lock);
        const auto end = queue->activeTasksRobustEnd();

        while (it != end && it->getLaneId() >= u8(ResourceMgrTask::LaneId::Lane5)) {
            it->removeFromQueue2();
            it->processOnCurrentThreadDirectly(mResourceControlThread);
            ++it;
        }

        unit = mUnitPool.alloc();
    }

    if (!unit->init(*arg.unit_init_arg))
        return nullptr;

    return unit;
}

void ResourceMgrTask::setActorCreateInitializerThreads(
    const SetActorCreateInitializerThreadsArg& arg) {
    mFlags.set(Flag::HasActorCreateInitializerThreads);
    mActorCreateInitializerThreads = arg.threads;
    stubbedLogFunction();
}

void ResourceMgrTask::clearActorCreateInitializerThreads() {
    mFlags.reset(Flag::HasActorCreateInitializerThreads);
    mActorCreateInitializerThreads = nullptr;
    stubbedLogFunction();
}

void ResourceMgrTask::pauseThreads() {
    stubbedLogFunction();
    mMovableMemoryThread->pauseAndWaitForAck();
    mMovableMemoryThread->cancelTasks(3);
    mResourceControlThread->pauseAndWaitForAck();
    mResourceMemoryThread->pauseAndWaitForAck();
    mResourceLoadingThread->pauseAndWaitForAck();
    stubbedLogFunction();
}

void ResourceMgrTask::resumeThreads() {
    stubbedLogFunction();
    mResourceLoadingThread->resume();
    mResourceMemoryThread->resume();
    mResourceControlThread->resume();
    mMovableMemoryThread->resume();
}

sead::SZSDecompressor* ResourceMgrTask::getSzsDecompressor() {
    mSzsDecompressorCS.lock();
    sead::SZSDecompressor* ptr = nullptr;
    OverlayArenaSystem::instance()->getSzsDecompressor(&ptr);
    return ptr;
}

void ResourceMgrTask::unlockSzsDecompressorCS() {
    mSzsDecompressorCS.unlock();
}

bool ResourceMgrTask::getUncompressedSize(u32* size, const sead::SafeString& path,
                                          sead::FileDevice* device) const {
    auto lock = sead::makeScopedLock(mSzsDecompressorCS);

    if (!device)
        device = mSeadMainFileDevice;

    sead::FileHandle handle;
    if (!device->tryOpen(&handle, path, sead::FileDevice::cFileOpenFlag_ReadOnly)) {
        stubbedLogFunction();
        return false;
    }

    u32 read_size = 0;
    handle.tryRead(&read_size, mOffsetReadBuf, 0x10);
    *size = sead::Mathu::roundUpPow2(sead::SZSDecompressor::getDecompSize(mOffsetReadBuf), 32);
    return true;
}

void ResourceMgrTask::clearUnits_() {
    const auto lock = sead::makeScopedLock(mUnitsCS);

    const int num_units = mUnits.size();
    if (num_units != 0 && returnFalse())
        stubbedLogFunction();

    for (auto& unit_ref : mUnits.robustRange()) {
        ResourceUnit* unit = &unit_ref;
        if (unit->mTask3.canSubmitRequest()) {
            mUnits.erase(unit);
            requestClearCache(&unit);
        }
    }

    if (mUnits.size() != 0 || (num_units != 0 && returnFalse()))
        stubbedLogFunction();
}

void ResourceMgrTask::systemCalc_() {
    if (mTask1->canSubmitRequest()) {
        TaskRequest request;
        request.mSynchronous = false;
        request.mHasHandle = false;
        request.mLaneId = u8(LaneId::Lane6);
        request.mThread = mResourceControlThread;
        request.mName = "res::System::calc";
        mTask1->submitRequest(request);
    }

    mTexHandleMgr->preCalc();
    updateCompaction();
    mTexHandleMgr->calc();
}

// NON_MATCHING: reordering
void ResourceMgrTask::setCompactionStopped(bool stopped) {
    u32 old_counter;
    if (stopped)
        old_counter = mCompactionCounter.decrement();
    else
        old_counter = mCompactionCounter.increment();

    stubbedLogFunction();
    if (mCompactionCounter == 0)
        stubbedLogFunction();
    else if (old_counter == 0)
        stubbedLogFunction();
}

bool ResourceMgrTask::isCompactionStopped() const {
    return mCompactionCounter == 0;
}

void ResourceMgrTask::requestCalc() {
    frm::WorkerSupportThreadMgr::instance()->submitRequest(2, &mSystemCalcFn);
}

void ResourceMgrTask::waitForCalc() {
    frm::WorkerSupportThreadMgr::instance()->waitForTask(2);
}

bool ResourceMgrTask::initTempResourceLoader(TempResourceLoader* loader,
                                             TempResourceLoader::InitArg& arg) {
    arg.work = mTexHandleMgr->getArchiveWork();
    return loader->init(arg);
}

bool ResourceMgrTask::isOutOfMemory() const {
    if (mFlags.isOn(Flag::OutOfMemory)) {
        mFlags.reset(Flag::OutOfMemory);
        return true;
    }

    {
        auto lock = sead::makeScopedLock(mArenasCS);
        for (const auto& arena : mArenas) {
            if (arena.checkIsOom())
                return true;
        }
    }

    if (mTexHandleMgr && mTexHandleMgr->isTooSlow(60)) {
        if (auto* play_report_mgr = PlayReportMgr::instance()) {
            if (auto* reporter = play_report_mgr->getReporter())
                reporter->addPanicReason(PanicReason::TextureHandleMgrSlow);
        }
        return true;
    }

    return false;
}

bool ResourceMgrTask::returnTrue1() {
    return true;
}

void ResourceMgrTask::clearCacheWithFileExtension(const sead::SafeString& extension) {
    stubbedLogFunction();
    const s32 idx = getCacheIdx(extension);
    stubbedLogFunction();
    mCaches[idx]->eraseUnits();
}

void ResourceMgrTask::clearAllCachesSynchronously(OverlayArena* arena) {
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane5));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane4));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane3));

    MemoryTaskRequest req;
    req.mLaneId = u8(LaneId::Lane9);
    req.mHasHandle = true;
    req.mSynchronous = true;
    req.mThread = mResourceMemoryThread;
    req.mDelegate = &mClearAllCachesFn;
    req.mName = "ClearAllCaches";
    req.mDeleteImmediately = false;
    req.mCount = -1;
    req.mHeapName = arena->getHeap()->getName();

    TaskMgrRequest task_mgr_request;
    task_mgr_request.request = &req;
    mResourceMemoryTaskMgr->submitRequest(task_mgr_request);
}

bool ResourceMgrTask::returnTrue() {
    return true;
}

bool ResourceMgrTask::return1() {
    return true;
}

void ResourceMgrTask::removeOverlayArena(OverlayArena* arena) {
    mTask.removeFromQueue();

    auto lock = sead::makeScopedLock(mArenasCS);
    mArenaIdx = 0;
    if (mArenas.isNodeLinked(arena)) {
        mArenas.erase(arena);
        stubbedLogFunction();
    }
}

void ResourceMgrTask::setPack(Handle* pack) {
    mPackHandle = pack;
    res::stubbedLogFunction();
}

void ResourceMgrTask::repairAllHandlesForSync() {
    if (mTexHandleMgr)
        mTexHandleMgr->repairAllHandlesForSync();
}

void ResourceMgrTask::setTexHandleMgrRepairEnabled(bool enabled) {
    if (mTexHandleMgr)
        mTexHandleMgr->setRepairEnabled(enabled);
}

bool ResourceMgrTask::isTexHandleMgrFlag2Set() const {
    return mTexHandleMgr->isFlag2Set();
}

void ResourceMgrTask::registerTexUnit(TextureHandleMgr::Unit* unit) {
    mTexUnits.pushBack(unit);
}

namespace {
/// Whether the compacted heaps should rebuild their free lists after a successful compaction
/// step. Enabled in patrol mode by initTexHandleMgr().
/// Marked volatile so that compactionThreadFunc reloads the flag after the compaction work
/// instead of hoisting the load above it.
volatile bool sRebuildHeapsAfterCompaction = false;
}  // namespace

void ResourceMgrTask::compactionThreadFunc(sead::Thread* thread, sead::MessageQueue::Element msg) {
    if (msg != 1)
        return;

    bool success;
    if (mCompactionRequestedMain != 0) {
        success = mCompactedHeapMain->compact();
        if (mCompactedHeapMain->mState == 3)
            mCompactionRequestedMain.exchange(0);
    } else {
        success = false;
    }

    if (mCounter.isFlagSet()) {
        if (mCompactionRequestedMip0 != 0) {
            success |= mCompactedHeapMip0->compact();
            if (mCompactedHeapMip0->mState == 3)
                mCompactionRequestedMip0.exchange(0);
        }
    }

    if (sRebuildHeapsAfterCompaction && success) {
        mCompactedHeapMain->rebuildFreeLists("Main", true);
        if (mCounter.isFlagSet())
            mCompactedHeapMip0->rebuildFreeLists("Mip0", true);
    }
}

bool ResourceMgrTask::initTexHandleMgr() {
    mTexHandleMgr->xx();

    if (!sRebuildHeapsAfterCompaction)
        sRebuildHeapsAfterCompaction = Patrol::instance() && Patrol::instance()->mIsPatrol;

    return true;
}

// NON_MATCHING: the compiler folds the trailing 0x750 header size into the factory's size
// constant, so the final addition is scheduled differently and the register allocation follows;
// the emission order of the computation and the result are the same.
u32 getRequiredBufferSizeForFile(const sead::SafeString& str, const GetRequiredBufferSizeArg& arg) {
    f32 size_multiplier = 1.0f;
    u32 size_constant = 0;
    u32 factory_size = sizeof(Resource);

    auto* f = arg.factory;
    if (sead::DynamicCast<EntryFactoryBase>(f) ||
        sead::DynamicCast<sead::DirectResourceFactoryBase>(f)) {
        auto* factory = static_cast<EntryFactoryBase*>(f);
        size_multiplier = factory->getSizeMultiplier();
        size_constant = factory->getSizeConstant();
        factory_size = factory->getResourceSize();
    }

    u32 file_size = arg.file_size_or_alloc_size;
    if (file_size == 0 && !arg.file_device->tryGetFileSize(&file_size, arg.str))
        return 0;

    if (arg.out_file_size)
        *arg.out_file_size = file_size;

    const u32 aligned_size = sead::Mathu::roundUpPow2(file_size, 32);
    return factory_size + size_constant + arg.load_data_alignment +
           u32(sead::Mathf::ceil(size_multiplier * f32(aligned_size))) + 0x750;
}

// NON_MATCHING: codegen only. The compiler lays the local buffers out in a different order, so
// this stack frame is 0x40 bytes larger and the same locals are addressed at shifted offsets; the
// alignment computation is also scheduled slightly differently and the branch selects the opposite
// operands for the same result. Every call, branch and stored value is identical.
void ResourceMgrTask::getHeapSizeForResLoad(ResourceSizeInfo* info,
                                            const GetResourceSizeInfoArg* arg) {
    if (!info || !arg)
        return;

    const s32 alignment = arg->load_data_alignment;
    const s32 min_alignment = 32;
    const s32 signed_alignment = sead::Mathi::fitSign(
        sead::Mathi::max(sead::Mathi::abs(alignment), min_alignment), alignment);
    const s32 positive_alignment = sead::Mathi::max(alignment, min_alignment);
    const s32 load_data_alignment = arg->compressed ? positive_alignment : signed_alignment;

    sead::FileDevice* file_device = arg->file_device;
    if (!file_device)
        file_device = arg->archive_res ? &mArchiveFileDev2 : mSeadMainFileDevice;

    if (arg->path_variant1)
        return;

    if (auto* archive_device = sead::DynamicCast<sead::ArchiveFileDevice>(file_device)) {
        if (arg->archive_res)
            static_cast<ArchiveFileDevice*>(archive_device)->setArchive(arg->archive_res);
    }

    info->is_archive_file_dev2 =
        sead::DynamicCast<sead::ArchiveFileDevice>(file_device) == &mArchiveFileDev2;
    info->file_device = file_device;

    const sead::SafeString str = arg->str;

    if (arg->alloc_size) {
        GetRequiredBufferSizeArg buf;
        buf.out_file_size = nullptr;
        buf.file_size_or_alloc_size = arg->alloc_size;
        buf.file_device = nullptr;
        buf.factory = arg->factory;
        buf.load_data_alignment = load_data_alignment;
        buf.str = "";

        const u32 size = getRequiredBufferSizeForFile(buf.str, buf);
        info->buffer_size = size;
        info->alloc_size = arg->alloc_size;
        if (arg->path.findIndex("Player_Animation") == -1)
            return;

        info->alloc_size = arg->alloc_size;
        info->buffer_size = arg->alloc_size;
        return;
    }

    void* userdata = arg->file_device;
    if (!userdata)
        userdata = arg->archive_res;
    const u32 resource_size = getResourceSize(arg->path, userdata);
    if (resource_size == 0) {
        sead::FixedSafeString<256> filename;
        sead::FixedStringBuilder<256> builder;
        builder.copy(arg->path.cstr());
        getResourceExtension(filename, builder);

        u32 out_file_size = 0;
        GetRequiredBufferSizeArg buf;
        buf.out_file_size = &out_file_size;
        buf.file_size_or_alloc_size = arg->alloc_size;
        buf.file_device = file_device;
        buf.factory = arg->factory;
        buf.load_data_alignment = load_data_alignment;
        buf.str = str;
        if (arg->compressed) {
            u32 uncompressed_size = 0;
            getUncompressedSize(&uncompressed_size, str, file_device);
            buf.file_size_or_alloc_size = uncompressed_size;
        }

        const u32 size = getRequiredBufferSizeForFile(buf.str, buf);
        if (size == 0)
            return;

        info->buffer_size = size;
        info->alloc_size = out_file_size;
        return;
    }

    if (arg->alloc_size)
        info->alloc_size = arg->alloc_size;
    else if (!GameConfig::getInstance()->mSkipBymlSarcSizeCheck &&
             (str.endsWith("byml") || str.endsWith("sarc"))) {
        u32 file_size = 0;
        if (!file_device->tryGetFileSize(&file_size, str)) {
            info->buffer_size = 0;
            info->alloc_size = 0;
            return;
        }
    }

    u32 factory_size;
    if (auto* factory = sead::DynamicCast<EntryFactoryBase>(arg->factory))
        factory_size = factory->getResourceSize() + 0x128;
    else
        factory_size = 0x148;

    const u32 total_size = info->alloc_size + factory_size;
    if (total_size + 0x40 > resource_size) {
        stubbedLogFunction();
        info->buffer_size =
            static_cast<u32>(static_cast<f32>(load_data_alignment + total_size + 0x48));
    } else {
        info->buffer_size = load_data_alignment + resource_size + 8;
    }
}

OverlayArena* ResourceMgrTask::getTexHandleMgrArena() const {
    return mTexHandleMgr->getArchiveWork()->getArena();
}

// NON_MATCHING: the loop's node bookkeeping and the first iteration's bounds arithmetic are
// scheduled differently (this compiler keeps the next-node pointer live across the loop body),
// but the control flow and the calls are identical.
void ResourceMgrTask::updateCompaction() {
    auto lock = sead::makeScopedLock(mCritSection3);

    if (mCounter.isFlagSet()) {
        if (mCompactionCounter == 0) {
            mCompactionRequestedMain.exchange(1);
            mCompactionRequestedMip0.exchange(1);
        }

        if (mCompactionRequestedMain != 0 || mCompactionRequestedMip0 != 0) {
            if (mCompactedHeapMain)
                mCompactedHeapMain->incrementCompactionCount();
            if (mCompactedHeapMip0)
                mCompactedHeapMip0->incrementCompactionCount();
            mCompactionThread->sendMessage(1, sead::MessageQueue::BlockType::NonBlocking);
        }
    }

    mTexHandleMgr->d();
    mTexHandleList->clearAllCache();

    for (TextureHandleMgr::Unit& unit : mTexUnits.robustRange())
        unit.clearHandles_();
    mTexUnits.clear();
}

// NON_MATCHING: instruction scheduling and register allocation differ (the request's delegate and
// user data are stored separately instead of as a pair, and the setup order differs); the logic is
// identical.
void ResourceMgrTask::defragAllMemoryMgr() {
    clearUnits_();

    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane5));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane4));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane3));

    if (!mTask2->canSubmitRequest()) {
        stubbedLogFunction();
        return;
    }

    mDefragTotalUnitCount = -1;
    mDefragDoneUnitCount = 0;

    mMovableMemoryThread->getTaskQueue()->blockTasksAndReloadThreads(u8(LaneId::Lane0));
    mMovableMemoryThread->getTaskQueue()->blockTasksAndReloadThreads(u8(LaneId::Lane1));
    mMovableMemoryThread->getTaskQueue()->blockTasksAndReloadThreads(u8(LaneId::Lane2));
    mMovableMemoryThread->getTaskQueue()->blockTasksAndReloadThreads(u8(LaneId::Lane3));
    mMovableMemoryThread->getTaskQueue()->blockTasksAndReloadThreads(u8(LaneId::Lane6));

    mMovableMemoryThread->getTaskQueue()->cancelTasks(u8(LaneId::Lane0));
    mMovableMemoryThread->getTaskQueue()->cancelTasks(u8(LaneId::Lane1));
    mMovableMemoryThread->getTaskQueue()->cancelTasks(u8(LaneId::Lane2));
    mMovableMemoryThread->getTaskQueue()->cancelTasks(u8(LaneId::Lane3));
    mMovableMemoryThread->getTaskQueue()->cancelTasks(u8(LaneId::Lane6));

    OverlayArena* arena = mTexHandleMgr->getArchiveWork()->getArena();

    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane5));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane4));
    mResourceControlThread->getTaskQueue()->waitForLaneToEmpty(u8(LaneId::Lane3));

    {
        MemoryTaskRequest req;
        req.mLaneId = u8(LaneId::Lane9);
        req.mHasHandle = true;
        req.mSynchronous = false;
        req.mThread = mResourceMemoryThread;
        req.mDelegate = &mClearAllCachesFn;
        req.mName = "ClearAllCaches";
        req.mDeleteImmediately = false;
        req.mCount = -1;
        req.mHeapName = arena->getHeap()->getName();

        TaskMgrRequest task_mgr_request;
        task_mgr_request.request = &req;
        mResourceMemoryTaskMgr->submitRequest(task_mgr_request);
    }

    {
        ControlTaskRequest req;
        req.mLaneId = u8(LaneId::Lane7);
        req.mHasHandle = true;
        req.mSynchronous = false;
        req.mThread = mResourceMemoryThread;
        req.mDelegate = &mDefragAllMemoryMgrFn;
        req.mName = "DefragAllMemoryMgr";
        mTask2->submitRequest(req);
    }
}

// NON_MATCHING: the loop's node bookkeeping is scheduled differently (this compiler keeps the
// next-node pointer live across the loop body); the logic is identical.
bool ResourceMgrTask::clearAllCachesInvoker(void* userdata) {
    auto* data = static_cast<MemoryTaskData*>(userdata);

    if (res::returnFalse())
        stubbedLogFunction();

    {
        auto lock = sead::makeScopedLock(mArenasCS);
        for (OverlayArena& arena : mArenas.robustRange()) {
            if (data->mHeapName.isEmpty()) {
                if (arena.isFlag1Set())
                    stubbedLogFunction();
                else
                    arena.clearCaches(-1, data->mDeleteImmediately);
            } else if (arena.getHeap()->getName() == data->mHeapName) {
                arena.clearCaches(-1, data->mDeleteImmediately);
            }
        }
    }

    if (res::returnFalse())
        stubbedLogFunction();

    return true;
}

// NON_MATCHING: the loops' node bookkeeping is scheduled differently and the result of
// clearCaches() is compared against zero instead of one; the logic is identical.
bool ResourceMgrTask::doClearCaches(void* userdata) {
    auto* data = static_cast<MemoryTaskData*>(userdata);

    if (res::returnFalse())
        stubbedLogFunction();

    auto lock = sead::makeScopedLock(mArenasCS);

    for (OverlayArena& arena : mArenas.robustRange()) {
        if (arena.isFlag1Set() && arena.clearCaches(data->mCount, data->mDeleteImmediately) > 0) {
            stubbedLogFunction();
            if (res::returnFalse())
                stubbedLogFunction();
            return true;
        }
    }

    for (OverlayArena& arena : mArenas.robustRange()) {
        if (!arena.isFlag1Set() && arena.clearCaches(data->mCount, data->mDeleteImmediately) > 0) {
            stubbedLogFunction();
            break;
        }
    }

    if (res::returnFalse())
        stubbedLogFunction();

    return true;
}

// NON_MATCHING: the loop's node bookkeeping is scheduled differently; the logic is identical.
bool ResourceMgrTask::defragMemory_readResDataInLargeBuf(void* userdata) {
    nn::os::GetSystemTick();
    stubbedLogFunction();

    u8* const buffer = new (mTexHandleMgr->getArchiveWork()->getArena()->getHeap(), -8,
                            std::nothrow) u8[0x1e00000];
    if (!buffer)
        mTexHandleMgr->getArchiveWork()->getArena()->destroy();

    {
        auto lock = sead::makeScopedLock(mArenasCS);
        mDefragTotalUnitCount = 0;
        for (OverlayArena& a : mArenas.robustRange()) {
            if (!a.isFlag1Set())
                mDefragTotalUnitCount += a.getNumUnits();
        }
    }

    for (OverlayArena& a : mArenas.robustRange()) {
        if (a.isFlag1Set())
            stubbedLogFunction();
        else
            a.defragMemoryStuff(buffer, 0x1e00000, &mDefragDoneUnitCount);
    }

    {
        sead::ScopedCurrentHeapSetter setter(
            mTexHandleMgr->getArchiveWork()->getArena()->getHeap());
        delete[] buffer;
    }

    stubbedLogFunction();

    mMovableMemoryThread->getTaskQueue()->unblockTasks(6);
    mMovableMemoryThread->getTaskQueue()->unblockTasks(3);
    mMovableMemoryThread->getTaskQueue()->unblockTasks(2);
    mMovableMemoryThread->getTaskQueue()->unblockTasks(1);
    mMovableMemoryThread->getTaskQueue()->unblockTasks(0);

    return true;
}

void ResourceMgrTask::jamThreadMessageQueuesAndWait() {
    stubbedLogFunction();
    mResourceLoadingThread->resumeAndWaitForAck();
    mResourceMemoryThread->resumeAndWaitForAck();
    mResourceControlThread->resumeAndWaitForAck();
    mMovableMemoryThread->resumeAndWaitForAck();
    stubbedLogFunction();
}

// NON_MATCHING: the type check emits an extra acquire barrier that the in-tree sead::DynamicCast
// does not, the heap size subtraction is not kept as wide, and the string setup is scheduled
// differently; the logic is identical.
void ResourceMgrTask::jamThreadMessageQueuesAndWait2() {
    auto* param = sead::DynamicCast<frm::RootTaskParam>(mParameter);
    if (!param) {
        stubbedLogFunction();
        adjustHeapAll();
        return;
    }

    sead::Heap* const movable_heap = OverlayArenaSystem::instance()->getMovableMemoryHeap();
    u8* const buffer = new (movable_heap, 8) u8[mMip0HeapSize - 0x2000];
    mCompactedHeapMip0Buffer = buffer;
    mCompactedHeapMip0 = CompactedHeap::create("Mip0", buffer, mMip0HeapSize - 0x2000, 0x1e);
    stubbedLogFunction();
    mCounter.setData(CounterBase::Data(mCompactedHeapMip0));
    mCounter.setFlag();
    movable_heap->adjust();
    mTexHandleMgr->rebuildArchiveWork();
    stubbedLogFunction();

    ResourceMgrTask* task = instance();
    stubbedLogFunction();
    task->mResourceLoadingThread->resumeAndWaitForAck();
    task->mResourceMemoryThread->resumeAndWaitForAck();
    task->mResourceControlThread->resumeAndWaitForAck();
    task->mMovableMemoryThread->resumeAndWaitForAck();
    stubbedLogFunction();

    s32 count = 0;
    mTexHandleMgr->repairAllHandles(&count);
}

void ResourceMgrTask::loadTaskRemoveCb(const TaskRemoveCallbackContext& ctx) {
    auto* data = static_cast<ControlTaskData*>(ctx.mUserData);
    auto* handle = data->mResHandle;

    if (res::returnFalse())
        stubbedLogFunction();

    handle->getTaskHandle().finalize();

    if (res::returnFalse())
        stubbedLogFunction();
}

void ResourceMgrTask::callCacheLoad2(TaskPostRunResult* result, const TaskPostRunContext& ctx) {
    auto* data = static_cast<ControlTaskData*>(ctx.mUserData);
    auto* handle = data->mResHandle;

    if (res::returnFalse())
        stubbedLogFunction();

    handle->getTaskHandle().finalize();
    result->setResult(false);

    if (res::returnFalse())
        stubbedLogFunction();
}

// NON_MATCHING: codegen only — the register allocator and instruction scheduler produce a
// different but equivalent instruction sequence (the path setup is hoisted differently and the
// status store is ordered differently); every call and the control flow are identical.
bool ResourceMgrTask::doLoadOnThread(void* userdata) {
    auto* data = static_cast<ControlTaskData*>(userdata);
    auto* handle = data->mResHandle;
    const auto& path = data->mResLoadReq.mPath;

    if (res::returnFalse())
        stubbedLogFunction();

    const s32 cache_idx = getCacheIdx(path);
    const Handle::Status status = mCaches[cache_idx]->loadResource(*data);

    if (res::returnFalse())
        stubbedLogFunction();

    handle->setStatusForResourceMgr_(status);
    return true;
}

bool ResourceMgrTask::calculateOverlayArenaHeapSizeStuff(void*) {
    auto lock = sead::makeScopedLock(mCritSection4);
    auto lock2 = sead::makeScopedLock(mArenasCS);

    auto arg = mHeapSizeArg;

    bool ret = false;
    auto* arena = mArenas.nth(mArenaIdx);
    if (arena) {
        arena->calculateHeapSizeStuff(arg);
        mTickTime.setNow();
        mArenaIdx = (mArenaIdx + 1) % mArenas.size();
        ret = true;
    }

    return ret;
}

}  // namespace ksys::res
