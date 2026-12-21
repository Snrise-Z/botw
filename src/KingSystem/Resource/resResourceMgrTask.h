#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <container/seadObjArray.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <filedevice/seadArchiveFileDevice.h>
#include <framework/seadCalculateTask.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <prim/seadStringBuilder.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadDelegateThread.h>
#include <thread/seadReadWriteLock.h>
#include <time/seadTickTime.h>
#include "KingSystem/Resource/resControlTask.h"
#include "KingSystem/Resource/resCounter.h"
#include "KingSystem/Resource/resInfoContainer.h"
#include "KingSystem/Resource/resTempResourceLoader.h"
#include "KingSystem/Resource/resTextureHandleMgr.h"
#include "KingSystem/Resource/resUnit.h"
#include "KingSystem/Resource/resUnitPool.h"
#include "KingSystem/System/OverlayArena.h"

namespace sead {
class Heap;
class Resource;
class SZSDecompressor;
class FileDevice;
class ResourceFactory;
class DirectResourceFactoryBase;
}  // namespace sead

namespace ksys {
class OverlayArena;

struct InitParams;

class TaskMgr;
class TaskPostRunResult;
class TaskThread;
}  // namespace ksys

namespace uking::ui {
sead::TaskBase* createMgrTaskByName(const char* name, const sead::TaskConstructArg& arg);
}  // namespace uking::ui

namespace ksys::res {

class Cache;
class CompactedHeap;
class ControlTaskData;
class EntryFactoryBase;
class MemoryTaskData;
class OffsetReadFileDevice;
class TextureHandleList;
class TextureHandleMgr;

class FileDevicePrefix {
public:
    FileDevicePrefix() = default;

    void* getUserData() const { return mUserData; }
    void setUserData(void* userdata) { mUserData = userdata; }

    const sead::SafeString& getPrefix() const { return mPrefix; }
    void setPrefix(const sead::SafeString& prefix) { mPrefix = prefix; }

    /// Whether a prefix mismatch should fall back to the unprefixed resource name.
    bool isFallbackToUnprefixed() const { return mFallbackToUnprefixed; }
    void setFallbackToUnprefixed(bool value) { mFallbackToUnprefixed = value; }

    void registerPrefix(const sead::SafeString& prefix, void* userdata, bool fallback);
    void registerPrefix(const char* prefix, void* userdata, bool fallback);
    void deregister();

    static constexpr size_t getListNodeOffset() { return offsetof(FileDevicePrefix, mListNode); }

private:
    sead::ListNode mListNode;
    void* mUserData = nullptr;
    sead::SafeString mPrefix;
    bool mFallbackToUnprefixed = false;
};
KSYS_CHECK_SIZE_NX150(FileDevicePrefix, 0x30);

// FIXME: very incomplete.
class ResourceMgrTask : public sead::CalculateTask, public sead::hostio::Node {
    SEAD_RTTI_OVERRIDE(ResourceMgrTask, sead::CalculateTask)
public:
    /// Task queue lanes (priority indices); the task queue runs lower lanes first.
    enum class LaneId {
        Lane0 = 0,
        Lane1 = 1,
        Lane2 = 2,
        Lane3 = 3,
        Lane4 = 4,
        Lane5 = 5,
        Lane6 = 6,
        Lane7 = 7,
        Lane8 = 8,
        Lane9 = 9,
        Lane10 = 10,
    };

    using ResourceUnitDelegate = sead::Delegate1RFunc<void*, bool>;
    using TaskCallback = sead::Delegate2Func<TaskPostRunResult*, const TaskPostRunContext&>;
    using MemoryTaskDelegate = sead::Delegate1R<ResourceMgrTask, void*, bool>;

    struct ResourceUnitDelegatePair {
        ResourceUnitDelegate fn;
        TaskCallback cb;
    };

    static ResourceMgrTask* instance() { return sInstance; }

    /// Initializes the resource manager task; called from ksys::preInitializeApp.
    static void init(const ksys::InitParams& params);

    void prepare() override;

    void insertOverlayArena(OverlayArena* arena);

    TaskThread* makeResourceLoadingThread(sead::Heap* heap, bool use_game_task_thread);

    void clearAllCaches(OverlayArena* arena);
    void requestClearAllCachesAndTexHandleCache();
    void requestClearAllCaches();
    void requestClearAllCachesForSync();
    bool initTexHandleMgr();
    void setTexHandleMgrRepairEnabled(bool enabled);
    bool isOutOfMemory() const;
    bool return1();
    OverlayArena* getTexHandleMgrArena() const;

    void requestDefragAllMemoryMgr();
    bool isDefragDone() const;
    f32 getDefragProgress() const;

    void registerFactory(sead::ResourceFactory* factory, const sead::SafeString& name);
    void unregisterFactory(sead::ResourceFactory* factory);

    s32 getCacheIdx(const sead::SafeString& path) const;

    void cancelTasks();
    void waitForTaskQueuesToEmpty();
    s32 getNumActiveTasksOnResLoadingThread() const;

    OffsetReadFileDevice* getOffsetReadFileDevice() const;
    sead::ArchiveFileDevice* getArchiveFileDev1();

    /// Adds or removes one in-progress synchronous load from mSyncLoadCount; the count gates
    /// Flag::NoSyncLoadInProgress.
    void updateSyncLoadCount(bool decrement);
    /// Records a resource load failure caused by running out of memory on the given heap.
    void setOutOfMemoryFlag(s32 heap_type);
    /// Clears the Flag::StarterPacksLoaded state once the starter packs have been unloaded.
    void resetStarterPacksLoaded();

    void copyLoadRequest(ILoadRequest* request, const sead::SafeString& path,
                         const ILoadRequest& source_request);

    EntryFactoryBase* getFactoryForPath(const sead::SafeString& path) const;
    EntryFactoryBase* getFactoryForExtensionAndFallBackToResBase(const sead::SafeString& path);
    void setSomePropertiesOnArgForLoad(LoadRequest* out, const sead::SafeString& path,
                                       const ILoadRequest& request);

    bool isFinalizing() const;

    Handle::Status requestLoad(Handle* handle, const sead::SafeString& path,
                               const ILoadRequest& request);
    void addSExtensionPrefix(sead::StringBuilder& builder) const;
    void dropSFromExtension(sead::StringBuilder& builder) const;
    Handle::Status requestLoadForSync(Handle* handle, const sead::SafeString& path,
                                      const ILoadRequest& request);
    void requestUnload(Handle* handle);
    void requestUnloadForSync(Handle* handle);

    void repairAllHandlesForSync();
    bool isTexHandleMgrFlag2Set() const;
    void registerTexUnit(TextureHandleMgr::Unit* unit);

    void registerUnit(ResourceUnit* unit);
    void deregisterUnit(ResourceUnit* unit);

    /// Removes a unit's heap from the given arena and releases the heap.
    void removeUnitFromArena(sead::Heap** heap, ResourceUnit* unit, OverlayArena* arena);

    void requestClearCache(ResourceUnit** p_unit, Task* task = nullptr);
    void requestClearCacheForSync(ResourceUnit** p_unit, bool clear_immediately,
                                  bool delete_immediately);

    void deleteUnit(ResourceUnit*& unit, bool sync);
    void requestDeleteUnit(ResourceUnit** p_unit);

    struct DirectLoadArg {
        LoadRequest req;
        sead::Heap* heap;
    };
    sead::DirectResource* load(const DirectLoadArg& arg);

    bool canUseSdCard() const;
    bool isHostPath(const sead::SafeString& path) const;

    bool dropSFromExtensionIfNeeded(const sead::SafeString& path,
                                    sead::BufferedSafeString& new_path, s32 dot_idx,
                                    const sead::SafeString& extension) const;

    void unloadSeadResource(sead::Resource* resource);

    u32 getResourceSize(const sead::SafeString& name, void* userdata) const;

    void registerFileDevicePrefix(FileDevicePrefix& prefix);
    void deregisterFileDevicePrefix(FileDevicePrefix& prefix);

    void callStubbedFunctionOnArenas();
    void updateResourceArenasFlag8();

    struct MakeHeapArg {
        bool _0 = false;
        u32 heap_size = 0;
        ResourceUnit* unit = nullptr;
        sead::SafeString path;
        OverlayArena* arena = nullptr;
        OverlayArena** out_arena1 = nullptr;
        OverlayArena** out_arena2 = nullptr;
    };
    KSYS_CHECK_SIZE_NX150(MakeHeapArg, 0x38);
    sead::Heap* makeHeapForUnit(const MakeHeapArg& arg);

    struct GetUnitArg {
        const ResourceUnit::InitArg* unit_init_arg;
        OverlayArena* arena;
    };
    ResourceUnit* clearCachesAndGetUnit(const GetUnitArg& arg);

    struct SetActorCreateInitializerThreadsArg {
        sead::PtrArray<TaskThread>* threads;
    };
    void setActorCreateInitializerThreads(const SetActorCreateInitializerThreadsArg& arg);
    void clearActorCreateInitializerThreads();

    void pauseThreads();
    void resumeThreads();

    void jamThreadMessageQueuesAndWait();
    void jamThreadMessageQueuesAndWait2();

    void defragAllMemoryMgr();

    sead::SZSDecompressor* getSzsDecompressor();
    void unlockSzsDecompressorCS();
    bool getUncompressedSize(u32* size, const sead::SafeString& path,
                             sead::FileDevice* device) const;

    void updateCompaction();
    void setCompactionStopped(bool stopped);
    bool isCompactionStopped() const;

    void requestCalc();
    void waitForCalc();

    bool initTempResourceLoader(TempResourceLoader* loader, TempResourceLoader::InitArg& arg);

    bool returnTrue1();

    void clearCacheWithFileExtension(const sead::SafeString& extension);
    void clearAllCachesSynchronously(OverlayArena* arena);

    bool returnTrue();

    struct ResourceSizeInfo {
        bool is_archive_file_dev2;
        u32 buffer_size;
        u32 alloc_size;
        sead::FileDevice* file_device;
    };
    KSYS_CHECK_SIZE_NX150(ResourceSizeInfo, 0x18);
    struct GetResourceSizeInfoArg {
        bool path_variant1;
        bool compressed;
        bool path_variant2;
        u32 alloc_size;
        sead::ArchiveRes* archive_res;
        sead::FileDevice* file_device;
        EntryFactoryBase* factory;
        u32 load_data_alignment;
        sead::SafeString str;  // TODO: rename
        sead::SafeString path;
    };
    KSYS_CHECK_SIZE_NX150(GetResourceSizeInfoArg, 0x48);

    void getResourceSizeInfo(ResourceSizeInfo* info, const GetResourceSizeInfoArg& arg);
    void getHeapSizeForResLoad(ResourceSizeInfo* info, const GetResourceSizeInfoArg* arg);

    void removeOverlayArena(OverlayArena* arena);

    TaskThread* getResourceLoadingThread() const { return mResourceLoadingThread; }
    TaskThread* getResourceControlThread() const { return mResourceControlThread; }
    TaskThread* getResourceMemoryThread() const { return mResourceMemoryThread; }
    TaskThread* getMovableMemoryThread() const { return mMovableMemoryThread; }

    ResourceUnitDelegatePair& getUnitInitLoadFn() { return mUnitInitLoadFn; }
    ResourceUnitDelegate& getUnitPrepareLoadFn() { return mUnitPrepareLoadFn; }
    auto& getUnitAdjustHeapFn() { return mUnitAdjustHeapFn; }
    ResourceUnitDelegatePair& getUnitClearCacheFn() { return mUnitClearCacheFn; }

    OverlayArena* getArenaForResourceL() { return &mArenaForResourceL; }

    friend bool isCompactionStopped();

    void setPack(Handle* pack);

private:
    enum class Flag {
        _1 = 1,
        _2 = 2,
        // Set by undecompiled code: disables loading from the resource pack and suppresses the
        // unload diagnostics.
        IsFinalizing = 4,
        // Whether the actor-create initializer thread list is currently set.
        HasActorCreateInitializerThreads = 8,
        // Set while no synchronous load is in progress.
        NoSyncLoadInProgress = 0x400,
        // Copied from RootTaskParam::boot_flag during prepare; no decompiled code reads it.
        BootFlag = 0x800,
        // A resource load reported out-of-memory on the main heap.
        OutOfMemory = 0x1000,
        // A resource load reported out-of-memory on a sound/audio heap.
        OutOfMemorySound = 0x2000,
        // A resource load reported out-of-memory on another heap.
        OutOfMemoryOther = 0x4000,
        // Whether the starter/title packs are loaded; cleared once they have been unloaded.
        StarterPacksLoaded = 0x20000,
    };

    enum class CacheControlFlag : u8 {
        ClearAllCachesRequested = 1,
    };

    explicit ResourceMgrTask(const sead::TaskConstructArg& arg);
    ~ResourceMgrTask();

    friend sead::TaskBase* uking::ui::createMgrTaskByName(const char* name,
                                                          const sead::TaskConstructArg& arg);

    bool calc_(void* userdata);
    void systemCalc_();
    bool callSystemCalc_(void* userdata);
    void clearUnits_();
    static void setInstance(ResourceMgrTask* task);

    bool clearAllCachesInvoker(void* userdata);
    bool doClearCaches(void* userdata);
    bool defragMemory_readResDataInLargeBuf(void* userdata);
    bool doLoadOnThread(void* userdata);
    void callCacheLoad2(TaskPostRunResult* result, const TaskPostRunContext& ctx);
    void loadTaskRemoveCb(const TaskRemoveCallbackContext& ctx);
    bool calculateOverlayArenaHeapSizeStuff(void* userdata);
    void compactionThreadFunc(sead::Thread* thread, sead::MessageQueue::Element msg);

    static ResourceMgrTask* sInstance;

    struct InstancePtrClearer {
        ~InstancePtrClearer() {
            if (mClearOnDestruction)
                ResourceMgrTask::sInstance = nullptr;
        }

        bool mClearOnDestruction = false;
    };
    InstancePtrClearer mInstancePtrClearer;

    mutable sead::TypedBitFlag<Flag> mFlags;
    sead::TypedBitFlag<CacheControlFlag> mCacheControlFlags;
    /// Size of the compacted heap used for mip 0 texture data.
    u32 mMip0HeapSize = 0;  // 0x17c
    sead::Heap* mResSystemHeap = nullptr;
    TaskThread* mResourceLoadingThread = nullptr;
    TaskThread* mResourceControlThread = nullptr;
    TaskThread* mResourceMemoryThread = nullptr;
    TaskThread* mMovableMemoryThread = nullptr;
    sead::PtrArray<TaskThread>* mActorCreateInitializerThreads = nullptr;
    TaskMgr* mResourceControlTaskMgr = nullptr;
    TaskMgr* mResourceMemoryTaskMgr;
    ControlTask* mControlTask = nullptr;
    Task* mTask1 = nullptr;
    Task* mTask2 = nullptr;
    Task* mTask3 = nullptr;

    EntryFactoryBase* mEntryFactoryBase = nullptr;
    EntryFactoryBase* mDefaultEntryFactory = nullptr;

    sead::Buffer<Cache*> mCaches;
    sead::FixedObjArray<s32, 4> mThreadIds;
    u8* mOffsetReadBuf = nullptr;
    mutable sead::CriticalSection mSzsDecompressorCS;
    sead::CriticalSection mFactoryCS;

    ResourceUnitDelegatePair mUnitInitLoadFn;
    ResourceUnitDelegate mUnitPrepareLoadFn;
    ResourceUnitDelegate mUnitAdjustHeapFn;
    ResourceUnitDelegatePair mUnitUnloadForSyncFn;
    ResourceUnitDelegatePair mUnitUnloadFn;
    ResourceUnitDelegatePair mUnitClearCacheForSyncFn;
    ResourceUnitDelegatePair mUnitClearCacheFn;

    MemoryTaskDelegate mClearAllCachesFn;
    MemoryTaskDelegate mClearCachesFn;
    MemoryTaskDelegate mDefragAllMemoryMgrFn;

    MemoryTaskDelegate mLoadFn;
    sead::Delegate2<ResourceMgrTask, TaskPostRunResult*, const TaskPostRunContext&> mLoadCb;
    sead::Delegate1<ResourceMgrTask, const TaskRemoveCallbackContext&> mLoadTaskRemoveCb;

    MemoryTaskDelegate mCalcFn;
    MemoryTaskDelegate mCalcArenaHeapSizeFn;
    ResourceUnitDelegate mUnitDelegate17;  // TODO: rename
    ResourceUnitDelegate mUnitDeleteFn;

    /// Number of units across all non-overlay arenas that take part in the current memory
    /// defragmentation pass; -1 when no pass is running.
    s32 mDefragTotalUnitCount = -1;
    /// Number of units the defragmentation pass has processed so far.
    s32 mDefragDoneUnitCount = 0;

    ResourceUnitPool mUnitPool;
    sead::CriticalSection mUnitsCS;
    sead::OffsetList<ResourceUnit> mUnits;
    sead::OffsetList<TextureHandleMgr::Unit> mTexUnits;

    sead::FileDevice* mSeadMainFileDevice = nullptr;
    OffsetReadFileDevice* mOffsetReadFileDevice = nullptr;
    Handle* mPackHandle = nullptr;
    sead::ArchiveFileDevice mArchiveFileDev1{nullptr};  // TODO: rename
    sead::ArchiveFileDevice mArchiveFileDev2{nullptr};  // TODO: rename
    sead::ArchiveFileDevice mArchiveFileDev3{nullptr};  // TODO: rename
    sead::CriticalSection mCritSection2;                // TODO: rename

    /// Cache index used by getCacheIdx() when a path's extension is not in mExtensions1.
    u32 mDefaultCacheIdx = 0;
    sead::ObjArray<sead::SafeString> mExtensions1;  // TODO: rename
    sead::ObjArray<sead::SafeString> mExtensions2;  // TODO: rename

    sead::OffsetList<OverlayArena> mArenas;
    mutable sead::CriticalSection mArenasCS;

    OverlayArena mArenaForResourceS;
    OverlayArena mArenaForResourceL;

    ResourceInfoContainer mResourceInfoContainer;

    sead::OffsetList<FileDevicePrefix> mFileDevicePrefixes;
    mutable sead::ReadWriteLock mFileDevicePrefixesLock;

    TextureHandleMgr* mTexHandleMgr = nullptr;
    TextureHandleList* mTexHandleList = nullptr;
    sead::CriticalSection mCritSection3;  // TODO: rename

    sead::Heap* mCompactedHeapMainSeadHeap = nullptr;
    u8* mCompactedHeapMainBuffer = nullptr;
    CompactedHeap* mCompactedHeapMain = nullptr;
    u8* mCompactedHeapMip0Buffer = nullptr;
    CompactedHeap* mCompactedHeapMip0 = nullptr;
    u8* mCompactedHeapMainBuffer2 = nullptr;
    sead::Atomic<u32> mCompactionCounter = 0;
    /// Set while the compaction thread still has to compact the main compacted heap; cleared
    /// once the heap reports that its compaction step is finished.
    sead::Atomic<u32> mCompactionRequestedMain = 0;
    /// Same as mCompactionRequestedMain, for the mip 0 compacted heap.
    sead::Atomic<u32> mCompactionRequestedMip0 = 0;
    sead::AnyDelegate2<sead::Thread*, sead::MessageQueue::Element> mCompactionThreadFn;
    sead::DelegateThread* mCompactionThread = nullptr;
    Counter mCounter;

    /// Number of synchronous loads that are currently in progress; when it drops to zero,
    /// Flag::NoSyncLoadInProgress is set.
    sead::Atomic<s32> mSyncLoadCount = 1;
    u32 _9c0d8c = 0;
    u32 mArenaIdx = 0;
    u32 _9c0d94;
    OverlayArena::HeapSizeArg mHeapSizeArg{1, 500};

    Task mTask;                           // TODO: rename
    sead::CriticalSection mCritSection4;  // TODO: rename
    sead::TickTime mTickTime;
    MemoryTaskDelegate mSystemCalcFn;
};
KSYS_CHECK_SIZE_NX150(sead::TaskBase, 0xd0);
KSYS_CHECK_SIZE_NX150(sead::MethodTreeNode, 0x98);
KSYS_CHECK_SIZE_NX150(ResourceMgrTask, 0x9c0eb8);

void clearAllCaches();

struct GetRequiredBufferSizeArg {
    u32* out_file_size;              // 0x00
    u32 file_size_or_alloc_size;     // 0x08
    sead::FileDevice* file_device;   // 0x10
    sead::ResourceFactory* factory;  // 0x18
    u32 load_data_alignment;         // 0x20
    sead::SafeString str;            // 0x28
};
KSYS_CHECK_SIZE_NX150(GetRequiredBufferSizeArg, 0x38);

/// Computes the buffer size required to load the file described by arg, taking the resource
/// factory's size multiplier and constant into account. Returns 0 if the file size is unknown.
u32 getRequiredBufferSizeForFile(const sead::SafeString& str, const GetRequiredBufferSizeArg& arg);

inline void FileDevicePrefix::registerPrefix(const sead::SafeString& prefix, void* userdata,
                                             bool fallback) {
    setUserData(userdata);
    setPrefix(prefix);
    if (fallback)
        setFallbackToUnprefixed(true);
    ResourceMgrTask::instance()->registerFileDevicePrefix(*this);
}

inline void FileDevicePrefix::registerPrefix(const char* prefix, void* userdata, bool fallback) {
    registerPrefix(sead::SafeString(prefix), userdata, fallback);
}

inline void FileDevicePrefix::deregister() {
    if (mListNode.isLinked())
        ResourceMgrTask::instance()->deregisterFileDevicePrefix(*this);
}

}  // namespace ksys::res
