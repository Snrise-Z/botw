#pragma once

#include <basis/seadTypes.h>
#include <common/aglGPUMemBlock.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <heap/seadExpHeap.h>
#include <heap/seadFrameHeap.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadTypedBitFlag.h>
#include <thread/seadCriticalSection.h>
#include <time/seadTickTime.h>
#include "KingSystem/Resource/resTempResourceLoader.h"
#include "KingSystem/Utils/Thread/Event.h"
#include "KingSystem/Utils/Thread/ManagedTaskHandle.h"
#include "KingSystem/Utils/Thread/Task.h"
#include "KingSystem/Utils/Thread/TaskMgr.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class Task;
class TaskMgr;
class TaskThread;
}  // namespace ksys

namespace ksys::res {

class ArchiveWork;
class CompactedHeap;
class Counter;
class TextureHandle;
class TextureHandleMgrTask;

// TODO: many members of this class are still unnamed.
class TextureHandleMgr {
public:
    struct InitArg {
        sead::Heap* heap;
        CompactedHeap* compacted_heap;
        Counter* counter;
        TaskThread* movable_memory_thread;
        /// Capacity used to size the manager's internal arrays.
        u32 capacity;
        void* root_data1;
        void* root_data2;
        /// Cleared when the owning task is destroyed.
        void* instance_ptr_clearer;
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x40);

    /// A unit holds the state for one texture handle slot.
    class Unit {
    public:
        explicit Unit(sead::Heap* heap);
        virtual ~Unit();

        /// Byte size of the data held by this unit.
        s32 getSize() const;
        /// True when the unit is in one of the states that use the .Tex1. file.
        bool isState6To8() const;
        /// Name/path of the resource associated with this unit.
        sead::SafeString getPath() const;
        /// Whether the unit is in a state that can be repaired.
        bool isRepairable() const;
        /// Finalizes the unit's managed task handle.
        void finalizeTaskHandle();
        /// Clears the unit's busy flag once its repair task has finished.
        void clearBusyFlag();

        /// Releases the texture handles held by this unit.
        void clearHandles_();

    private:
        friend class TextureHandleMgr;
        u64 _08;                              // 0x08
        u64 _10;                              // 0x10
        u32 _18;                              // 0x18
        u32 _1c;                              // 0x1c
        ksys::Event mEvent;                   // 0x20
        u8 _60[0x20];                         // 0x60
        u8 _80[0x20];                         // 0x80
        sead::ListImpl mList;                 // 0xa0
        sead::CriticalSection mCS;            // 0xb8
        u8 _f8[0x38];                         // 0xf8
        ksys::ManagedTaskHandle mTaskHandle;  // 0x130
        u16 _158;                             // 0x158
        u8 _15a[6];                           // 0x15a
        void* _160;                           // 0x160
        void* _168;                           // 0x168
        u32 _170;                             // 0x170
        u32 _174;                             // 0x174
        u8 _178;                              // 0x178
        u8 _179[0x7f];                        // 0x179
        u8 _1f8[0xa2];                        // 0x1f8
        u8 _29a[0x37e];                       // 0x29a
    };
    KSYS_CHECK_SIZE_NX150(Unit, 0x618);

    /// Bookkeeping node for the unit free lists; the first field doubles as the
    /// free list link while the node is unused.
    struct UnitListNode {
        union {
            Unit* mUnit;
            UnitListNode* mNextFree;
        };
        sead::ListNode mListNode;  // 0x08
    };

    /// Intrusive list of unit nodes whose list node is always at the same offset.
    class UnitList : public sead::ListImpl {
    public:
        void pushBack(UnitListNode* node) { ListImpl::pushBack(&node->mListNode); }
        void erase(UnitListNode* node) { ListImpl::erase(&node->mListNode); }
        UnitListNode* popFront() {
            sead::ListNode* node = ListImpl::popFront();
            if (!node)
                return nullptr;
            return reinterpret_cast<UnitListNode*>(reinterpret_cast<u8*>(node) -
                                                   offsetof(UnitListNode, mListNode));
        }
    };

    /// Task request used to run texture repairs on the internal task manager.
    class TaskRequest : public ksys::TaskRequest {
        SEAD_RTTI_OVERRIDE(TaskRequest, ksys::TaskRequest)
    public:
        using ksys::TaskRequest::TaskRequest;

        u32 mFlags = 0x1000001;            // 0x50
        bool mHasHash = false;             // 0x54
        u8 _55[3];                         // 0x55
        void* mResource = nullptr;         // 0x58
        TextureHandle* mHandle = nullptr;  // 0x60
        void* mData = nullptr;             // 0x68
        sead::SafeString mTextureName;     // 0x70
        u32 mTextureFlags = 0;             // 0x80
        sead::SafeString mPath;            // 0x88
        u32 mHash = 0;                     // 0x98
        Unit* mUnit = nullptr;             // 0xa0
        void* mArg = nullptr;              // 0xa8
        void* _b0 = nullptr;               // 0xb0
        sead::SafeString _b8;              // 0xb8
    };
    KSYS_CHECK_SIZE_NX150(TaskRequest, 0xc8);

    TextureHandleMgr();
    virtual ~TextureHandleMgr();

    bool init(const InitArg& arg);

    void preCalc();
    void calc();

    ArchiveWork* getArchiveWork() const;
    void clearAllCache();

    /// Whether the manager is currently in its initial (Flag2::Initial) state.
    bool isFlag2Set() const;

    static void setInstance(TextureHandleMgr* instance);
    static void setInstance2(TextureHandleMgr* instance);

private:
    friend class ResourceMgrTask;
    friend class TextureHandle;
    enum class Flag : u8 {
        // Toggled by setRepairEnabled; doCalc only runs the periodic repair pass while this is
        // set, and the texture processing paths require it together with ArchiveReady.
        RepairEnabled = 0x1,
        // Set by undecompiled code once the texture archive is usable.
        ArchiveReady = 0x2,
        // Toggled together with RepairEnabled by setRepairEnabled.
        ArchiveRebuilding = 0x4,
    };

    enum class Flag2 : u8 {
        // Set at construction; the manager's initial state, queried by isFlag2Set.
        Initial = 0x2,
        // Set by repairAllHandles when a repair pass detected a slow operation; consumed by
        // isTooSlow.
        TooSlow = 0x4,
    };

    /// Arguments passed to the texture validation task.
    struct ValidateArg {
        u32 mFlags;                     // 0x00
        bool mHasHash;                  // 0x04
        u8 mReserved[3];                // 0x05
        void* mResource;                // 0x08
        TextureHandle* mHandle;         // 0x10
        void* mData;                    // 0x18
        sead::SafeString mTextureName;  // 0x20
        u32 mTextureFlags;              // 0x30
        sead::SafeString mPath;         // 0x38
        u32 mHash;                      // 0x48
    };
    KSYS_CHECK_SIZE_NX150(ValidateArg, 0x50);

    /// Arguments passed to the texture invalidation task.
    struct InvalidateArg {
        bool mWait;              // 0x00
        bool mSynchronous;       // 0x01
        u8 mReserved[6];         // 0x02
        TextureHandle* mHandle;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(InvalidateArg, 0x10);

    bool validateUser(const ValidateArg& arg);
    bool invalidateUser(const InvalidateArg& arg);
    bool doCalc(void* arg);
    bool invoked2(void* arg);
    bool invoked3(void* arg);
    bool invoked4(void* arg);
    bool invoked5(void* arg);
    bool invoked6(void* arg);
    bool bfres_file_stuff(void* arg);
    bool bfres_file_stuff_2(void* arg);
    void repairExecute(TaskPostRunResult* result, const TaskPostRunContext& ctx);
    void invoked7(TaskPostRunResult* result, const TaskPostRunContext& ctx);
    void invoked8(const TaskRemoveCallbackContext& ctx);
    void invoked9(const TaskRemoveCallbackContext& ctx);
    bool isTooSlow(s32 seconds);
    void repairHandleForSync(Unit* unit);
    bool repairTexture(Unit* unit);

    /// Issues the "RepairAllHandles(ForSync)" task request on the internal task manager.
    void repairAllHandlesForSync();

    /// Enables or disables the periodic repair pass; Flag::ArchiveRebuilding follows the same
    /// state.
    void setRepairEnabled(bool enabled);

    void x(Unit* unit);
    /// Starts a repair task for every repairable unit, updating *count with the number of
    /// units it processed.
    void repairAllHandles(s32* count);
    /// Recreates the texture ArchiveWork after the compacted heap it depends on was rebuilt.
    void rebuildArchiveWork();
    void xx();
    void d();

    sead::TypedBitFlag<Flag, u8> mFlags;        // 0x08
    sead::TypedBitFlag<Flag2, u8> mFlags2;      // 0x09
    u8 _0a[2];                                  // 0x0a
    u32 _0c = 0;                                // 0x0c
    sead::FrameHeap* mFrameHeap;                // 0x10
    sead::ExpHeap* mArchiveSystemHeap;          // 0x18
    CompactedHeap* mCompactedHeap;              // 0x20
    Counter* mCounter;                          // 0x28
    ksys::Task* mTask;                          // 0x30
    u32 mNumTasks;                              // 0x38
    ksys::Task** mTasks;                        // 0x40
    ksys::TaskMgr* mTaskMgr;                    // 0x48
    TaskThread* mMovableMemoryThread;           // 0x50
    sead::CriticalSection mCS;                  // 0x58
    sead::TickTime mLastCalcTick;               // 0x98
    sead::TickTime mLastTooSlowTick;            // 0xa0
    u32 mNumUnits;                              // 0xa8
    Unit** mUnits;                              // 0xb0
    UnitList mUnitList;                         // 0xb8
    UnitListNode* mFreeNode;                    // 0xd0
    UnitListNode* mNodePool;                    // 0xd8
    u32 mNodeCapacity;                          // 0xe0
    UnitList mPendingList;                      // 0xe8
    UnitListNode* mFreeNode2;                   // 0x100
    UnitListNode* mNodePool2;                   // 0x108
    u32 mNodeCapacity2;                         // 0x110
    sead::OffsetList<UnitListNode> mThirdList;  // 0x118
    void* _130 = nullptr;                       // 0x130

    sead::Delegate1R<TextureHandleMgr, void*, bool> mDoCalcDelegate;           // 0x138
    sead::Delegate1R<TextureHandleMgr, void*, bool> mInvoked2Delegate;         // 0x158
    sead::Delegate1R<TextureHandleMgr, void*, bool> mInvoked3Delegate;         // 0x178
    sead::Delegate1R<TextureHandleMgr, void*, bool> mInvoked4Delegate;         // 0x198
    sead::Delegate1R<TextureHandleMgr, void*, bool> mBfresFileStuffDelegate;   // 0x1b8
    sead::Delegate1R<TextureHandleMgr, void*, bool> mBfresFileStuff2Delegate;  // 0x1d8
    sead::Delegate1R<TextureHandleMgr, void*, bool> mInvoked5Delegate;         // 0x1f8

    sead::Delegate2<TextureHandleMgr, TaskPostRunResult*, const TaskPostRunContext&>
        mRepairExecuteDelegate;  // 0x218
    sead::Delegate2<TextureHandleMgr, TaskPostRunResult*, const TaskPostRunContext&>
        mInvoked7Delegate;  // 0x238

    sead::Delegate1<TextureHandleMgr, const TaskRemoveCallbackContext&> mInvoked9Delegate;  // 0x258
    sead::Delegate1<TextureHandleMgr, const TaskRemoveCallbackContext&> mInvoked8Delegate;  // 0x278

    sead::Delegate1R<TextureHandleMgr, void*, bool> mInvoked6Delegate;  // 0x298

    u8 _2b8[0x320];                          // 0x2b8
    TextureHandle* mTextureHandle;           // 0x5d8
    TempResourceLoader mTempResourceLoader;  // 0x5e0
    ArchiveWork* mArchiveWork;               // 0x768
    u8 _770[0x118];                          // 0x770
    nn::gfx::MemoryPool mMemoryPool;         // 0x888
    agl::GPUMemBlock<u8> mTexMemBlock;       // 0x9a8
    u8 _9e0[0x120];                          // 0x9e0
    nn::gfx::MemoryPool mMemoryPool2;        // 0xb00
    agl::GPUMemBlock<u8> mTexMemBlock2;      // 0xc20
    u8 _c58[0x120];                          // 0xc58

    static TextureHandleMgr* sInstance;
};
KSYS_CHECK_SIZE_NX150(TextureHandleMgr, 0xd78);

}  // namespace ksys::res
