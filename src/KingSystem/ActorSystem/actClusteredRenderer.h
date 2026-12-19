#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <gsys/gsysIModelProcedural.h>
#include <gsys/gsysIResourceEditor.h>
#include <heap/seadHeap.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include <thread/seadDelegateThread.h>
#include <thread/seadMessageQueue.h>
#include <thread/seadThread.h>
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglGPUMemAddr.h"
#include "common/aglGPUMemBlock.h"

namespace gsys {
class G3dResModelEx;
class Model;
class ModelScene;
}  // namespace gsys

namespace ksys::map {
class MapProperties;
}

namespace ksys::act {

class Actor;

/// The header of a cluster resource ("PrOD" container).
struct ClusterFileHeader {
    char mMagic[4];        // 0x00
    u8 mVersion;           // 0x04
    u8 mFlag;              // 0x05
    u16 _06;               // 0x06
    u32 mEndian;           // 0x08
    u32 mDataSize;         // 0x0c
    u32 mData;             // 0x10 (first word of the swapped payload)
    s32 mNumClusters;      // 0x14
    u32 mNameTableOffset;  // 0x18
    u32 _1c;               // 0x1c
};
KSYS_CHECK_SIZE_NX150(ClusterFileHeader, 0x20);

/// One instance of an actor inside a cluster resource.
struct ClusterFileInstance {
    sead::Vector3f mPosition;  // 0x00
    sead::Vector3f mRotation;  // 0x0c
    f32 mScale;                // 0x18
    f32 _1c;                   // 0x1c
};
KSYS_CHECK_SIZE_NX150(ClusterFileInstance, 0x20);

/// One entry of a cluster resource: the instances that use one model.
struct ClusterFileEntry {
    u32 mSize;                         // 0x00
    u32 mCount;                        // 0x04
    s32 mNameOffset;                   // 0x08
    u32 _0c;                           // 0x0c
    ClusterFileInstance mInstances[];  // 0x10
};
KSYS_CHECK_SIZE_NX150(ClusterFileEntry, 0x10);

class ClusteredRenderer : public gsys::IModelProcedural, public gsys::IResourceEditor {
    SEAD_RTTI_OVERRIDE(ClusteredRenderer, IModelProcedural)
public:
    /// A model that is instantiated for a cluster.
    struct Model {
        const char* name;        // 0x00
        res::ResDerived handle;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(Model, 0x58);

    /// A single actor of a cluster.
    struct Actor {
        gsys::G3dResModelEx* mModelResource;  // 0x00
        void* effect;                         // 0x08
        sead::BoundBox3f bounds;              // 0x10
        bool mIsVisible;                      // 0x28
        u8 _29[7];                            // 0x29
        void* model;                          // 0x30
    };
    KSYS_CHECK_SIZE_NX150(Actor, 0x38);

    /// A single instance of an actor inside a cell.
    struct Instance {
        sead::Matrix34f matrix;   // 0x00
        u32 clusterIndex;         // 0x30
        sead::Vector3f position;  // 0x34
        f32 scale;                // 0x40
    };
    KSYS_CHECK_SIZE_NX150(Instance, 0x44);

    /// A cell of the spatial grid that clusters belong to.
    struct Cell {
        sead::BoundBox3f bounds;   // 0x00
        sead::BoundBox3f bounds2;  // 0x18
        u32* mask;                 // 0x30
        u32 count;                 // 0x38
        u8 _3c[4];                 // 0x3c
        Instance* instances;       // 0x40
    };
    KSYS_CHECK_SIZE_NX150(Cell, 0x48);

    /// The data that is loaded from a cluster resource.
    struct Cluster {
        sead::Buffer<Cell*> cells;             // 0x00
        sead::Buffer<Actor> actors;            // 0x10
        sead::Buffer<Model> models;            // 0x20
        sead::Buffer<const char*> mainModels;  // 0x30
        sead::Buffer<const char*> bfres;       // 0x40
        u8 _50[0x10];                          // 0x50
        sead::Heap* heap;                      // 0x60
        sead::Atomic<u32> status;              // 0x68
        u32 cellX;                             // 0x6c
        u32 cellY;                             // 0x70
        f32 offsetX;                           // 0x74
        f32 offsetY;                           // 0x78
        /// Non-zero while a load of this cluster has been requested but not yet started.
        sead::Atomic<u32> mLoadRequested;  // 0x7c
        u32 mAppliedMaskVersion;           // 0x80
        u32 mMaskVersion;                  // 0x84
        u32* mask;                         // 0x88
        u32 id;                            // 0x90
        /// Bit 0: the cluster's model resources have been created and must be released.
        u32 mFlags;  // 0x94
    };

    /// A single runtime cluster: a 9x9 spatial grid of cells.
    struct ClusterGrid {
        /// One entry of the spatial grid. The first field is a pointer to the cell's data, the
        /// remaining fields are the cell's bookkeeping.
        struct GridCell {
            void* _00;  // 0x00
            void* _08;  // 0x08
            u32 _10;    // 0x10
            u32 _14;    // 0x14
            void* _18;  // 0x18
            void* _20;  // 0x20
            void* _28;  // 0x28
            void* _30;  // 0x30
            void* _38;  // 0x38
        };
        KSYS_CHECK_SIZE_NX150(GridCell, 0x40);

        GridCell cells[9][9];       // 0x00
        u8 _1440[0x2628 - 0x1440];  // 0x1440
    };
    KSYS_CHECK_SIZE_NX150(ClusterGrid, 0x2628);

    /// Arguments passed by the placement manager when the renderer is created.
    struct InitArg {
        sead::Heap* mHeap;                   // 0x00
        sead::Heap* mDLHeap;                 // 0x08
        sead::Heap* mDebugHeap;              // 0x10
        gsys::ModelScene* mScene;            // 0x18
        map::MapProperties* mMapProperties;  // 0x20
        s32 mThreadPriority;                 // 0x28
        u32 mClusterHeapSize;                // 0x2c
        u32 mDLHeapSize;                     // 0x30
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x38);

    ClusteredRenderer();
    ~ClusteredRenderer() override;

    void init(const InitArg& arg);
    void startThread();
    void stopThread();
    void destroy();

    /// Loads a cluster resource and builds the spatial index for it.
    u32 load(Cluster* cluster, res::Handle* handle, u32 id);

    void requestDraw();

private:
    void loadThreadStep(sead::Thread* thread, sead::MessageQueue::Element msg);
    /// The renderer's runtime clusters and their resources.
    struct ClusterData {
        Cluster* clusters[4];     // 0x00
        Cluster* active[4];       // 0x20
        res::Handle* handles[4];  // 0x40
        u32 numInstances;         // 0x60
        u32 _64;                  // 0x64
        ClusterGrid* instances;   // 0x68
    };

    /// Creates the runtime cluster state, the cluster heaps and the spatial grid buffers.
    static ClusterData* createClusterData(size_t max_allocatable_size, sead::Heap* heap,
                                          sead::Heap* debug_heap, u32 cluster_heap_size,
                                          s32 num_grids);

    void initCluster(ClusterGrid* cluster);
    void loadX(ClusterData* container, u32 id);
    void onActorUpdate(ksys::act::Actor* actor);

    /// A pending cluster load tracked by the renderer.
    struct LoadEntry {
        union {
            LoadEntry* next;   // 0x00
            Cluster* cluster;  // 0x00
        };
        res::Handle* handle;  // 0x08
        u32 status;           // 0x10
        u32 mFlags;           // 0x14
        sead::ListNode node;  // 0x18
    };
    KSYS_CHECK_SIZE_NX150(LoadEntry, 0x28);

    /// A list of pending cluster loads.
    struct LoadList : sead::ListImpl {
        using sead::ListImpl::pushBack;
    };

    s32 mTileX = 0xffff;                           // 0xe8
    s32 mTileY = 0xffff;                           // 0xec
    ClusterData* mClusterData = nullptr;           // 0xf0
    sead::Heap* mHeap = nullptr;                   // 0xf8
    u8 _100[0x8] = {};                             // 0x100
    gsys::Model* mModel = nullptr;                 // 0x108
    sead::FixedSafeString<64> mName;               // 0x110
    LoadList mLoadList;                            // 0x168
    LoadEntry* mFreeList = nullptr;                // 0x180
    LoadEntry* mLoadEntries = nullptr;             // 0x188
    u32 mLoadCapacity = 0;                         // 0x190
    u8 _194[0x4] = {};                             // 0x194
    sead::CriticalSection mCS;                     // 0x198
    sead::CriticalSection mCS2;                    // 0x1d8
    sead::CriticalSection mCS3;                    // 0x218
    u8 _258[0x300] = {};                           // 0x258
    u32 mQueueCountA = 0;                          // 0x558
    u32 mQueueCountB = 0;                          // 0x55c
    u8 _560[0x300] = {};                           // 0x560
    u32 mQueueCountC = 0;                          // 0x860
    u32 mQueueCountD = 0;                          // 0x864
    u8 _868[0x300] = {};                           // 0x868
    u32 mQueueCountE = 0;                          // 0xb68
    u32 mQueueCountF = 0;                          // 0xb6c
    agl::GPUMemBlock<unsigned char> mGPUMemBlock;  // 0xb70

    /// A singly linked free list of fixed-size blocks; the first word of a free block is the
    /// pointer to the next one.
    struct BlockPool {
        void* mFree = nullptr;  // 0x00
        void* mBase = nullptr;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(BlockPool, 0x10);

    BlockPool mUniformBlockPool;      // 0xba8: 0x100-byte blocks inside mGPUMemBlock
    BlockPool mDisplayListPool;       // 0xbb8: 0x728-byte blocks allocated from mHeap
    u8 _bc8[0x10] = {};               // 0xbc8
    agl::GPUMemAddrBase mGPUMemAddr;  // 0xbd8
    sead::Heap* mDLHeap = nullptr;    // 0xbf0
    u64 mDLHeapSize = 0;              // 0xbf8
    sead::Delegate2<ClusteredRenderer, sead::Thread*, sead::MessageQueue::Element> mLoadDelegate{
        this, &ClusteredRenderer::loadThreadStep};    // 0xc00
    s32 mThreadPriority = 0x14;                       // 0xc20
    sead::Heap* mThreadHeap = nullptr;                // 0xc28
    sead::DelegateThread* mThread = nullptr;          // 0xc30
    u32 mCounterC38 = 1;                              // 0xc38
    u32 mCounterC3c = 1;                              // 0xc3c
    u32 mCounterC40 = 1;                              // 0xc40
    s32 mDrawDelay = 0;                               // 0xc44
    sead::AnyDelegate1<ksys::act::Actor*> mDelegate;  // 0xc48
    /// Thresholds that decide whether a cluster's models are loaded in full detail.
    u32 mMaxAllocatableSizeThreshold = 0;  // 0xc68
    u32 mFreeSizeThreshold = 0;            // 0xc6c
    /// The highest LOD level and the distance that LOD level 0 corresponds to.
    u32 mMaxLodLevel = 0;       // 0xc70
    f32 mLodDistanceScale = 0;  // 0xc74
    u8 _c78[0x20] = {};         // 0xc78
    u32 _c98 = 0;               // 0xc98
    u32 mFlags = 0x100000;      // 0xc9c
};

KSYS_CHECK_SIZE_NX150(ClusteredRenderer, 0xca0);

}  // namespace ksys::act
