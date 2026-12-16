#include "KingSystem/Resource/resTextureHandleMgr.h"
#include "KingSystem/Resource/resTextureHandle.h"

#include <heap/seadHeapMgr.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Resource/resArchiveWork.h"
#include "KingSystem/Resource/resCompactedHeap.h"
#include "KingSystem/Resource/resCounter.h"
#include "KingSystem/Resource/resSystem.h"
#include "KingSystem/Resource/resTextureHandleMgrTask.h"
#include "KingSystem/System/OverlayArenaSystem.h"
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Utils/Thread/TaskQueueBase.h"
#include "KingSystem/Utils/Thread/TaskThread.h"

namespace ksys::res {

TextureHandleMgr* TextureHandleMgr::sInstance = nullptr;

void TextureHandleMgr::setInstance(TextureHandleMgr* instance) {
    sInstance = instance;
}

// NON_MATCHING: the order of the four independent node capacity/count stores differs.
TextureHandleMgr::TextureHandleMgr()
    : mFlags{}, mFlags2{Flag2::Initial}, mFrameHeap(nullptr), mArchiveSystemHeap(nullptr),
      mCompactedHeap(nullptr), mCounter(nullptr), mTask(nullptr), mNumTasks(0), mTasks(nullptr),
      mTaskMgr(nullptr), mMovableMemoryThread(nullptr), mNumUnits(0), mUnits(nullptr),
      mFreeNode(nullptr), mNodePool(nullptr), mNodeCapacity(0), mFreeNode2(nullptr),
      mNodePool2(nullptr), mNodeCapacity2(0), mTextureHandle(nullptr), mArchiveWork(nullptr) {
    mThirdList.initOffset(8);
}

// NON_MATCHING: the compiler lowers the unit and task cleanup loops with different
// index arithmetic than the original.
TextureHandleMgr::~TextureHandleMgr() {
    mTextureHandle->~TextureHandle();

    if (mArchiveWork) {
        mArchiveWork->~ArchiveWork();
        operator delete(mArchiveWork);
    }
    mArchiveWork = nullptr;

    if (mArchiveSystemHeap)
        mArchiveSystemHeap->destroy();

    for (s32 i = 0; i < s32(mNumUnits); ++i)
        mUnits[i]->~Unit();

    if (mTaskMgr)
        mTaskMgr->~TaskMgr();

    for (u32 i = 0; i < mNumTasks; ++i) {
        mTasks[i]->~Task();
        mTasks[i] = nullptr;
    }

    if (mTask)
        mTask->~Task();

    mTexMemBlock.freeBuffer();
    mTexMemBlock2.freeBuffer();

    mFrameHeap->destroy();
}

void TextureHandleMgr::preCalc() {}
bool TextureHandleMgr::isTooSlow(s32 seconds) {
    if (mFlags2.isOff(Flag2::TooSlow))
        return false;

    sead::TickTime now;
    const sead::TickSpan span = now.diff(mLastTooSlowTick);
    if (span.toS64() / sead::TickSpan::makeFromSeconds(1).toS64() < seconds)
        return false;

    mLastTooSlowTick.setNow();
    mFlags2.reset(Flag2::TooSlow);
    stubbedLogFunction();
    return true;
}

void TextureHandleMgr::calc() {
    if (!mTask->canSubmitRequest())
        return;

    ksys::TaskRequest req;
    req.mHasHandle = false;
    req.mSynchronous = false;
    req.mLaneId = 8;
    req.mThread = mMovableMemoryThread;
    req.mName = "TextureHandleMgr::calc";
    mTask->submitRequest(req);
}

// NON_MATCHING: sead::ListImpl::popFront is emitted as a call instead of being inlined,
// and the elapsed-time comparison is lowered differently.
bool TextureHandleMgr::doCalc(void* arg) {
    if (mCompactedHeap->mState != 3)
        return true;

    const u32 value = mCompactedHeap->mField5dbc;
    if (((value >> 20) & 0xfff) > 0xe)
        return true;

    mCS.lock();

    s64 total_size = s32(value);
    while (mPendingList.size() > 0) {
        UnitListNode* node = mPendingList.popFront();
        if (!node)
            break;

        Unit* unit = node->mUnit;
        node->mNextFree = mFreeNode2;
        mFreeNode2 = node;

        if (!unit)
            break;

        total_size += unit->getSize();
        x(unit);

        if (total_size >= 0xf00000)
            break;
    }

    mCS.unlock();

    if (!mFlags.isOn(Flag::RepairEnabled)) {
        mFlags2.reset(Flag2::TooSlow);
    } else {
        sead::TickTime now;
        const sead::TickSpan span = now.diff(mLastCalcTick);
        if (span.toS64() / sead::TickSpan::makeFromSeconds(1).toS64() >= 2) {
            mLastCalcTick.setNow();
            s32 count = 0;
            repairAllHandles(&count);
        }
    }

    return true;
}

// NON_MATCHING: instruction scheduling and register allocation differ throughout.
bool TextureHandleMgr::init(const InitArg& arg) {
    mCompactedHeap = arg.compacted_heap;
    mCounter = arg.counter;
    mFrameHeap = sead::FrameHeap::create(0, "TextureHandleMgr", arg.heap, 8,
                                         sead::Heap::HeapDirection::cHeapDirection_Forward, false);
    mMovableMemoryThread = arg.movable_memory_thread;

    setInstance2(this);
    setInstance(this);

    mFrameHeap->getFreeSize();

    const u32 capacity = arg.capacity;
    if (capacity != 0) {
        mUnits = new (mFrameHeap, std::nothrow) Unit*[capacity];
        if (mUnits)
            mNumUnits = capacity;

        mNodePool = reinterpret_cast<UnitListNode*>(new (mFrameHeap, std::nothrow)
                                                        u8[sizeof(UnitListNode) * capacity]);
        if (mNodePool) {
            for (u32 i = 0; i < capacity - 1; ++i)
                mNodePool[i].mNextFree = &mNodePool[i + 1];
            mNodePool[capacity - 1].mNextFree = nullptr;
            mFreeNode = mNodePool;
            mNodeCapacity = capacity;
        }

        mNodePool2 = reinterpret_cast<UnitListNode*>(new (mFrameHeap, std::nothrow)
                                                         u8[sizeof(UnitListNode) * capacity]);
        if (mNodePool2) {
            for (u32 i = 0; i < capacity - 1; ++i)
                mNodePool2[i].mNextFree = &mNodePool2[i + 1];
            mNodePool2[capacity - 1].mNextFree = nullptr;
            mFreeNode2 = mNodePool2;
            mNodeCapacity2 = capacity;
        }
    }

    for (u32 i = 0; i < capacity; ++i) {
        Unit* unit = new (mFrameHeap) Unit(mFrameHeap);
        if (mUnitList.size() < s32(mNodeCapacity)) {
            UnitListNode* node = mFreeNode;
            mFreeNode = node->mNextFree;
            node->mUnit = unit;
            node->mListNode = {};
            mUnitList.pushBack(node);
        }
    }

    mDoCalcDelegate.bind(this, &TextureHandleMgr::doCalc);
    mInvoked2Delegate.bind(this, &TextureHandleMgr::invoked2);
    mInvoked3Delegate.bind(this, &TextureHandleMgr::invoked3);
    mInvoked4Delegate.bind(this, &TextureHandleMgr::invoked4);
    mBfresFileStuffDelegate.bind(this, &TextureHandleMgr::bfres_file_stuff);
    mBfresFileStuff2Delegate.bind(this, &TextureHandleMgr::bfres_file_stuff_2);
    mInvoked5Delegate.bind(this, &TextureHandleMgr::invoked5);
    mRepairExecuteDelegate.bind(this, &TextureHandleMgr::repairExecute);
    mInvoked7Delegate.bind(this, &TextureHandleMgr::invoked7);
    mInvoked9Delegate.bind(this, &TextureHandleMgr::invoked9);
    mInvoked8Delegate.bind(this, &TextureHandleMgr::invoked8);
    mInvoked6Delegate.bind(this, &TextureHandleMgr::invoked6);

    mTask = new (mFrameHeap) ksys::Task(mFrameHeap);
    {
        ksys::TaskDelegateSetter setter;
        setter.setDelegate(&mDoCalcDelegate);
        mTask->setDelegate(setter);
    }

    constexpr u32 cNumTasks = 2;
    mTasks = new (mFrameHeap, std::nothrow) ksys::Task*[cNumTasks];
    if (mTasks)
        mNumTasks = cNumTasks;

    for (u32 i = 0; i < mNumTasks; ++i) {
        auto* task = new (mFrameHeap) TextureHandleMgrTask(mFrameHeap);
        ksys::TaskDelegateSetter setter;
        task->setDelegate(setter);
        mTasks[i] = task;
    }

    mTaskMgr = new (mFrameHeap) ksys::TaskMgr(mFrameHeap);
    mTaskMgr->init<TextureHandleMgrTask>(2000, mFrameHeap);

    mTextureHandle = new (mFrameHeap) TextureHandle();

    mFrameHeap->adjust();

    mArchiveSystemHeap =
        sead::ExpHeap::create(0, "Texture_ArchiveSystem", arg.heap, 8,
                              sead::Heap::HeapDirection::cHeapDirection_Forward, false);

    mArchiveWork = new (mArchiveSystemHeap) ArchiveWork();
    {
        ArchiveWork::InitArg a;
        a.arena_set_flag_8 = true;
        a.arena_size = 0;
        a.heap = mArchiveSystemHeap;
        a.arena_heap = OverlayArenaSystem::instance()->getTexArcWorkHeap();
        a.arena_heap2 = util::getDebugHeap();
        a.name = "TextureArchiveWork";

        if (!mArchiveWork->init(a)) {
            mArchiveSystemHeap->adjust();
            stubbedLogFunction();
            return false;
        }
    }

    mArchiveSystemHeap->adjust();
    {
        TempResourceLoader::InitArg a;
        a.work = mArchiveWork;
        mTempResourceLoader.init(a);
    }
    stubbedLogFunction();
    stubbedLogFunction();
    return true;
}

// NON_MATCHING: the compiler schedules the independent field stores of the stack
// request in a different order and picks different registers; the logic is identical.
void TextureHandleMgr::repairHandleForSync(Unit* unit) {
    TaskRequest req;
    req.mLaneId = 6;
    req.mThread = mMovableMemoryThread;
    req.mDelegate = &mBfresFileStuffDelegate;
    req.mRemoveCallback = &mInvoked8Delegate;
    req.mPostRunCallback = &mRepairExecuteDelegate;
    req.mFlags = 0x1000001;
    req.mName = "RepairHandle(ForSync)";
    req.mArg = unit;

    ksys::TaskMgrRequest mgr_req;
    mgr_req.request = &req;
    mgr_req.handle = &unit->mTaskHandle;
    mTaskMgr->submitRequest(mgr_req);

    stubbedLogFunction();
}

// NON_MATCHING: the compiler schedules the independent field stores of the stack
// request in a different order and picks different registers; the logic is identical.
void TextureHandleMgr::clearAllCache() {
    TaskRequest req;
    req.mHasHandle = false;
    req.mSynchronous = false;
    req.mLaneId = 7;
    req.mThread = mMovableMemoryThread;
    req.mDelegate = &mInvoked2Delegate;
    req.mFlags = 0x1000001;
    req.mName = "Texture::ClearAllCache";

    ksys::TaskMgrRequest mgr_req;
    mgr_req.request = &req;
    mTaskMgr->submitRequest(mgr_req);
}

bool TextureHandleMgr::isFlag2Set() const {
    return mFlags2.isOn(Flag2::Initial);
}

ArchiveWork* TextureHandleMgr::getArchiveWork() const {
    return mArchiveWork;
}

// NON_MATCHING: instruction scheduling and register allocation differ; the frame is
// two words smaller.
bool TextureHandleMgr::repairTexture(Unit* unit) {
    TaskRequest req;
    req.mHasHandle = false;
    req.mSynchronous = true;
    req.mLaneId = 0;
    req.mThread = mMovableMemoryThread;
    req.mDelegate = &mBfresFileStuffDelegate;
    req.mRemoveCallback = &mInvoked8Delegate;
    req.mPostRunCallback = &mRepairExecuteDelegate;
    req.mFlags = 0x1000001;
    req.mName = unit->isState6To8() ? "toTex1" : "RepairTexture";
    req.mArg = unit;
    req.mHasHandle = true;
    req.mSynchronous = false;

    ksys::TaskMgrRequest mgr_req;
    mgr_req.request = &req;
    mgr_req.handle = &unit->mTaskHandle;
    return mTaskMgr->trySubmitRequest(mgr_req);
}

// NON_MATCHING: the independent request field initialisations are scheduled in a different order.
void TextureHandleMgr::repairAllHandlesForSync() {
    TaskRequest req;
    req.mLaneId = 6;
    req.mThread = mMovableMemoryThread;
    req.mDelegate = &mInvoked5Delegate;
    req.mName = "RepairAllHandles(ForSync)";

    ksys::TaskMgrRequest mgr_req;
    mgr_req.request = &req;
    mTaskMgr->submitRequest(mgr_req);
}

// NON_MATCHING: independent field copies are scheduled in a different order, and the flag word and
// the hash flag are copied with two narrower stores instead of one combined store.
bool TextureHandleMgr::validateUser(const ValidateArg& arg) {
    TaskRequest req;
    req.mLaneId = 4;
    req.mThread = mMovableMemoryThread;
    req.mDelegate = &mInvoked3Delegate;
    req.mFlags = arg.mFlags;
    req.mHasHash = arg.mHasHash;
    req.mResource = arg.mResource;
    req.mHandle = arg.mHandle;
    req.mData = arg.mData;
    req.mTextureName = arg.mTextureName;
    req.mTextureFlags = arg.mTextureFlags;
    req.mPath = arg.mPath;
    req.mHash = arg.mHash;
    req.mName = "Texture::ValidateUser";

    ksys::ManagedTaskHandle handle;
    ksys::TaskMgrRequest mgr_req;
    mgr_req.request = &req;
    mgr_req.handle = &handle;
    mTaskMgr->submitRequest(mgr_req);

    if (handle.getStatus() == ksys::ManagedTaskHandle::Status::TaskRemoved) {
        stubbedLogFunction();
        arg.mHandle->setStatus(4);
        return false;
    }
    return handle.didTaskCompleteSuccessfully();
}

// NON_MATCHING: independent field stores are scheduled in a different order, and the unsigned
// status value is widened differently when passed to restore_.
bool TextureHandleMgr::invalidateUser(const InvalidateArg& arg) {
    auto* handle = arg.mHandle;
    auto* owner = handle->mOwner;
    const u32 status = handle->getStatus();
    handle->release_();

    TaskRequest req;
    req.mHasHandle = arg.mSynchronous;
    req.mSynchronous = arg.mSynchronous;
    req.mLaneId = 5;
    req.mThread = mMovableMemoryThread;
    req.mDelegate = &mInvoked4Delegate;
    req.mFlags = 0x1000001;
    req.mName = "Texture::InvalidateUser";
    req.mUnit = owner;

    ksys::TaskMgrRequest mgr_req;
    mgr_req.request = &req;

    if (arg.mWait) {
        mTaskMgr->submitRequest(mgr_req);
        return true;
    }
    if (mTaskMgr->trySubmitRequest(mgr_req))
        return true;
    handle->restore_(owner, status);
    return false;
}

// NON_MATCHING: the path temporary uses a different stack slot, the conditional task name is
// lowered as a conditional assignment instead of a branch, and the cleanup branches are laid out
// differently.
void TextureHandleMgr::repairExecute(TaskPostRunResult* result, const TaskPostRunContext& ctx) {
    auto* data = static_cast<TextureHandleMgrTaskData*>(ctx.mUserData);
    if (!sead::IsDerivedFrom<TextureHandleMgrTaskData>(data))
        return;

    Unit* unit = data->mArg;

    auto cleanup = [this, unit] {
        if (mTempResourceLoader.isLoading() || mTempResourceLoader.isSuccess())
            mTempResourceLoader.unload();
        unit->finalizeTaskHandle();
        unit->clearBusyFlag();
    };

    if (ctx.mCancelled) {
        cleanup();
        return;
    }

    sead::SafeString path = unit->getPath();
    if (path.findIndex(".Tex1.") == -1) {
        if (mFlags.isOff(Flag::RepairEnabled)) {
            cleanup();
            return;
        }
    } else {
        auto* queue = mMovableMemoryThread->getTaskQueue();
        if (queue && queue->countTasksInLane(1) >= 1) {
            cleanup();
            return;
        }
        if (mFlags.isOff(Flag::RepairEnabled) || mFlags.isOff(Flag::ArchiveReady)) {
            cleanup();
            return;
        }
    }

    if (!unit->isRepairable()) {
        cleanup();
        return;
    }

    if (!mTempResourceLoader.isLoading() && !mTempResourceLoader.isSuccess()) {
        unit->finalizeTaskHandle();
        unit->clearBusyFlag();
        return;
    }

    TaskRequest req(false);
    req.mName = unit->isState6To8() ? "toTex1Execute" : "RepairExecute";
    req.mLaneId = 3;
    req.mHasHandle = true;
    req.mSynchronous = false;
    req.mThread = mMovableMemoryThread;
    req.mDelegate = &mInvoked6Delegate;
    req.mPostRunCallback = &mRepairExecuteDelegate;
    req.mRemoveCallback = &mInvoked9Delegate;
    req.mArg = unit;

    ksys::TaskMgrRequest mgr_req;
    mgr_req.task = static_cast<ksys::ManagedTask*>(ctx.mTask);
    mgr_req.request = &req;
    mgr_req.handle = &unit->mTaskHandle;

    const bool ok = mTaskMgr->trySubmitRequest(mgr_req);
    if (!ok) {
        unit->finalizeTaskHandle();
        unit->clearBusyFlag();
    }
    result->setResult(ok);
}

}  // namespace ksys::res
