#include "KingSystem/ActorSystem/actClusteredRenderer.h"

#include <algorithm>
#include <cmath>
#include <cstring>

#include <basis/seadNew.h>
#include <gsys/gsysModel.h>
#include <gsys/gsysModelScene.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMathNumbers.h>
#include <prim/seadEndian.h>
#include <prim/seadMemUtil.h>
#include <prim/seadScopedLock.h>
#include <resource/seadResource.h>
#include <thread/seadThreadUtil.h>
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/ActorSystem/actDebug.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/Map/mapProperties.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"

namespace ksys::act {

// NON_MATCHING: codegen only. The original tail-merges the early-return unlock paths into a
// single block, materialises the bounding box constants with 32-bit stores and re-reads the
// cluster id after reacquiring the lock (a discarded load). This build emits a separate unlock
// block, uses 64-bit immediate stores and drops the discarded load; register allocation and
// instruction scheduling also differ. The observable behaviour is the same.
u32 ClusteredRenderer::load(Cluster* cluster, res::Handle* handle, u32 id) {
    mCS.lock();

    if (!handle->isSuccess() || cluster->id != id) {
        mCS.unlock();
        return 1;
    }

    auto* resource = sead::DynamicCast<sead::DirectResource>(handle->getResource());
    if (!resource) {
        mCS.unlock();
        return 3;
    }

    u8* data = resource->getRawData();
    if (!data) {
        mCS.unlock();
        return 3;
    }

    auto* header = reinterpret_cast<ClusterFileHeader*>(data);
    if (header->mMagic[0] != 'P' || header->mMagic[1] != 'r' || header->mMagic[2] != 'O' ||
        header->mMagic[3] != 'D' || header->mVersion != 1 || header->mFlag != 0) {
        header = nullptr;
    } else if (header->mEndian != 1) {
        header->mEndian = sead::Endian::swapU32(header->mEndian);
        header->mDataSize = sead::Endian::swapU32(header->mDataSize);
        u32* p = &header->mData;
        u32* end = reinterpret_cast<u32*>(reinterpret_cast<u8*>(p) + header->mDataSize);
        for (; p < end; ++p)
            *p = sead::Endian::swapU32(*p);
    }

    const f32 offsetX = cluster->offsetX;
    const f32 offsetY = cluster->offsetY;
    const s32 numClusters = header->mNumClusters;
    cluster->mAppliedMaskVersion = 0;
    cluster->mMaskVersion = 0;
    cluster->mask = nullptr;

    if (numClusters == 0) {
        mCS.unlock();
    } else {
        const u32 numWords = (u32(numClusters) + 3) >> 2;
        const size_t maskSize = (numWords + 1) * 4;
        u32* mask = static_cast<u32*>(cluster->heap->alloc(maskSize, 8));
        mask[0] = numWords;
        memset(mask + 1, 0, numWords * 4);
        cluster->mask = mask;

        cluster->cells.tryAllocBuffer(400, cluster->heap);

        if (cluster->actors.tryAllocBuffer(numClusters, cluster->heap)) {
            for (s32 i = 0; i < numClusters; ++i) {
                Actor& actor = cluster->actors(i);
                actor.mModelResource = nullptr;
                actor.effect = nullptr;
                actor.bounds.setUndef();
                actor.mIsVisible = false;
                actor.model = nullptr;
            }
        }

        cluster->models.tryAllocBuffer(numClusters, cluster->heap);

        // The original requests a 4-byte alignment for the two string buffers.
        cluster->mainModels.tryAllocBuffer(numClusters, cluster->heap, -4);
        cluster->bfres.tryAllocBuffer(numClusters, cluster->heap, -4);

        const s32 numCells = cluster->cells.size();
        for (s32 i = 0; i < numCells; ++i)
            cluster->cells(i) = nullptr;
        const s32 numMainModels = cluster->mainModels.size();
        for (s32 i = 0; i < numMainModels; ++i)
            cluster->mainModels(i) = nullptr;
        const s32 numBfres = cluster->bfres.size();
        for (s32 i = 0; i < numBfres; ++i)
            cluster->bfres(i) = nullptr;

        mCS.unlock();

        u16 hist[400];
        memset(hist, 0, sizeof(hist));

        // First pass: load the models used by each cluster and count the cells it occupies.
        const auto* entry = reinterpret_cast<const ClusterFileEntry*>(header + 1);
        for (s32 i = 0; i < numClusters; ++i) {
            sead::FixedSafeString<256> name;
            mCS.lock();
            if (cluster->id != id) {
                mCS.unlock();
                return 1;
            }
            const s32 count = entry->mCount;
            const char* src = nullptr;
            if (header->mNameTableOffset != 0)
                src = reinterpret_cast<const char*>(header) + header->mNameTableOffset;
            src += entry->mNameOffset;
            name.copy(src);
            const s32 entrySize = entry->mSize;
            mCS.unlock();

            act::InfoData::ModelInfo modelInfo;
            act::InfoData::instance()->getModelInfo(name.cstr(), modelInfo);
            if (modelInfo.bfres != nullptr) {
                res::LoadRequest request;
                request.mRequester = "act::ClusteredRenderer";
                request.mIsOnDemandLoad = true;
                sead::FormatFixedSafeString<128> path("Model/%s.bfres", modelInfo.bfres);
                cluster->models[i].handle.requestLoad(path, &request);
                cluster->models[i].name = act::InfoData::instance()->getName(name.cstr());
                cluster->mainModels[i] = modelInfo.mainModel;
                cluster->bfres[i] = modelInfo.bfres;
            }

            const ClusterFileInstance* rec = entry->mInstances;
            for (s32 j = 0; j < count; ++j) {
                if (cluster->id != id)
                    return 1;
                const s32 x = sead::Mathi::clamp(
                    sead::Mathf::floor((rec->mPosition.x - offsetX) / 25.0f), 0, 19);
                const s32 z = sead::Mathi::clamp(
                    sead::Mathf::floor((rec->mPosition.z - offsetY) / 25.0f), 0, 19);
                hist[z * 20 + x]++;
                ++rec;
            }

            entry = reinterpret_cast<const ClusterFileEntry*>(reinterpret_cast<const u8*>(entry) +
                                                              entrySize + sizeof(ClusterFileEntry));
        }

        // Second pass: create the cells and put the instances into them.
        const auto* entry2 = reinterpret_cast<const ClusterFileEntry*>(header + 1);
        for (s32 clusterIndex = 0; clusterIndex < numClusters; ++clusterIndex) {
            mCS.lock();
            if (cluster->id != id) {
                mCS.unlock();
                return 1;
            }
            const s32 count = entry2->mCount;
            const s32 entrySize = entry2->mSize;
            mCS.unlock();

            const ClusterFileInstance* rec = entry2->mInstances;
            for (s32 j = 0; j < count; ++j) {
                if (cluster->id != id)
                    return 1;

                const f32 posx = rec->mPosition.x;
                const f32 posy = rec->mPosition.y;
                const f32 posz = rec->mPosition.z;
                const f32 rotx = rec->mRotation.x;
                const f32 roty = rec->mRotation.y;
                const f32 rotz = rec->mRotation.z;
                const f32 scale = rec->mScale;

                const s32 x =
                    sead::Mathi::clamp(sead::Mathf::floor((posx - offsetX) / 25.0f), 0, 19);
                const s32 z =
                    sead::Mathi::clamp(sead::Mathf::floor((posz - offsetY) / 25.0f), 0, 19);
                const s32 index = z * 20 + x;

                Cell* cell = cluster->cells[index];
                const f32 dx = posx - offsetX;
                const f32 dz = posz - offsetY;
                if (dz > 600.0f || dx < -100.0f || dx > 600.0f || dz < -100.0f) {
                    const auto lock = sead::makeScopedLock(mCS);
                }

                u32 cur;
                if (cell == nullptr) {
                    cell = new (cluster->heap, 8) Cell;
                    cell->bounds.setUndef();
                    cell->bounds2.setUndef();
                    cell->mask = nullptr;
                    cell->count = 0;
                    cell->instances = nullptr;

                    cell->mask = static_cast<u32*>(cluster->heap->alloc(maskSize, 8));
                    cell->mask[0] = numWords;
                    memset(cell->mask + 1, 0, numWords * 4);

                    const u32 numInstances = hist[index];
                    if (numInstances != 0) {
                        cell->instances =
                            new (cluster->heap, 0x100, std::nothrow) Instance[numInstances];
                        if (cell->instances != nullptr)
                            cell->count = numInstances;
                    }

                    cluster->cells[index] = cell;
                    hist[index] = 0;
                    cur = 0;
                } else {
                    cur = hist[index];
                }

                cell->mask[(clusterIndex >> 5) + 1] |= 1u << (clusterIndex & 0x1f);
                hist[index] = cur + 1;

                Instance* instance = nullptr;
                if (cur < cell->count)
                    instance = cell->instances + cur;

                const f32 sx = sead::Mathf::sin(sead::Mathf::deg2rad(rotx));
                const f32 sy = sead::Mathf::sin(sead::Mathf::deg2rad(roty));
                const f32 sz = sead::Mathf::sin(sead::Mathf::deg2rad(rotz));
                const f32 cx = sead::Mathf::cos(sead::Mathf::deg2rad(rotx));
                const f32 cy = sead::Mathf::cos(sead::Mathf::deg2rad(roty));
                const f32 cz = sead::Mathf::cos(sead::Mathf::deg2rad(rotz));

                instance->matrix.m[0][0] = scale * cy * cz;
                instance->matrix.m[0][1] = scale * (sx * sy * cz - sz * cx);
                instance->matrix.m[0][2] = scale * (sx * sz + sy * cx * cz);
                instance->matrix.m[0][3] = posx;
                instance->matrix.m[1][0] = scale * sz * cy;
                instance->matrix.m[1][1] = scale * (sx * sy * sz + cx * cz);
                instance->matrix.m[1][2] = scale * (sy * sz * cx - sx * cz);
                instance->matrix.m[1][3] = posy;
                instance->matrix.m[2][0] = -scale * sy;
                instance->matrix.m[2][1] = scale * sx * cy;
                instance->matrix.m[2][2] = scale * cx * cy;
                instance->matrix.m[2][3] = posz;
                instance->clusterIndex = clusterIndex;
                instance->position.set(posx, posy, posz);
                instance->scale = scale;

                rec += 1;
            }

            entry2 = reinterpret_cast<const ClusterFileEntry*>(
                reinterpret_cast<const u8*>(entry2) + entrySize + sizeof(ClusterFileEntry));
        }
    }

    if (!cluster->status.compareExchange(4, 5))
        return 1;
    return 0;
}

ClusteredRenderer::~ClusteredRenderer() = default;

// NON_MATCHING: codegen only. The original emits one memset over the whole member area before
// running the member constructors and then writes the few non-zero members; this build instead
// zero-initialises the members with individual stores and two smaller block fills and orders a
// few of the stores differently. The same fields are set to the same values.
ClusteredRenderer::ClusteredRenderer() {
    mGPUMemAddr.invalidate();

    mDelegate = sead::Delegate1<ClusteredRenderer, ksys::act::Actor*>(
        this, &ClusteredRenderer::onActorUpdate);

    mMaxAllocatableSizeThreshold = 0x180000;
    mFreeSizeThreshold = 0x480000;
    mMaxLodLevel = 2;
    mLodDistanceScale = 30.0f;
    mFlags = 0x100000;
}

// NON_MATCHING: codegen only. The original and this build perform the same operations in the
// same order, but instruction scheduling, stack slot assignment and the loop form differ (the
// original re-reads the cluster data each iteration and keeps a redundant conditional selection
// that this build folds into a multiply-add).
void ClusteredRenderer::startThread() {
    if (!(mFlags & 0x40000000))
        return;

    mDrawDelay = 3;
    mFlags |= 0x80000;

    mThread = new (mThreadHeap, std::nothrow)
        sead::DelegateThread("act::ClusteredRenderer", &mLoadDelegate, mThreadHeap,
                             sead::ThreadUtil::ConvertPrioritySeadToPlatform(mThreadPriority),
                             sead::MessageQueue::BlockType::Blocking, 0x7fffffff, 0x100000, 1);

    mFlags &= ~0x40000000;

    sead::CoreIdMask mask{sead::CoreId::cSub1};
    mThread->setAffinity(mask);
    mThread->start();

    if (mQueueCountA != mQueueCountB || mQueueCountC != mQueueCountD ||
        mQueueCountE != mQueueCountF) {
        mThread->sendMessage(1, sead::MessageQueue::BlockType::NonBlocking);
    }

    {
        const auto lock = sead::makeScopedLock(mCS2);
        if (mClusterData->numInstances > 0) {
            initCluster(mClusterData->instances);
            for (u32 i = 1; i < mClusterData->numInstances; ++i)
                initCluster(mClusterData->instances + i);
        }
    }
}

void ClusteredRenderer::requestDraw() {
    if ((mFlags & 0x22) == 0x22) {
        if (mDrawDelay <= 0)
            mModel->requestDraw();
        else
            --mDrawDelay;
    }

    mCounterC3c = mCounterC38;
}

// NON_MATCHING: codegen only. The same operations are performed in the same order, but
// instruction scheduling, loop unrolling and register allocation differ: the two tile
// coordinates are merged into one wider store, the free-list induction steps are ordered
// differently, and a few stores and branches around the heap and pool setup are scheduled
// differently. The observable behaviour is the same.
void ClusteredRenderer::init(const InitArg& arg) {
    mFlags |= 0x40080001;

    // Only the centre of the unit bound is reset here; the radius is set once the scene is known.
    *reinterpret_cast<sead::Vector3f*>(mUnitBoundPtr) = sead::Vector3f::zero;
    mClusterData = nullptr;
    mTileX = 0xffff;
    mTileY = 0xffff;

    if (arg.mMapProperties != nullptr)
        mFlags |= 2;
    else
        mFlags &= ~2;

    if (arg.mMapProperties != nullptr && arg.mMapProperties->getType() != 1)
        mFlags |= 8;
    else
        mFlags &= ~8;

    if (arg.mMapProperties != nullptr)
        arg.mMapProperties->getMapType(mName);

    if ((mFlags & 2) != 0) {
        const u32 cluster_heap_size = arg.mClusterHeapSize * 4 + 0x400000;
        const u32 max_allocatable_size = arg.mHeap->getMaxAllocatableSize(8);
        sead::Heap* cluster_heap =
            sead::ExpHeap::create(std::min(cluster_heap_size, max_allocatable_size), "clustered",
                                  arg.mHeap, 8, sead::Heap::cHeapDirection_Forward, false);

        mClusterData =
            createClusterData(cluster_heap->getMaxAllocatableSize(8), cluster_heap, arg.mDebugHeap,
                              arg.mClusterHeapSize, arg.mScene->getNumViews());

        // The entries are only constructed when they are loaded, so the pool is raw storage.
        LoadEntry* entries = reinterpret_cast<LoadEntry*>(new (cluster_heap, 8, std::nothrow)
                                                              u8[sizeof(LoadEntry) * 4]);
        if (entries != nullptr) {
            mFreeList = entries;
            for (s32 i = 0; i < 3; ++i)
                entries[i].next = &entries[i + 1];
            entries[3].next = nullptr;
            mLoadEntries = entries;
            mLoadCapacity = 4;
        }

        if (arg.mScene != nullptr) {
            initializeModelProcedural(1, arg.mScene->getNumViews(), cluster_heap);
            setProcedualPassName(0, "act::ClusteredRenderer");
            setRenderStateBit(0, 0);
            enableRenderViewOption(static_cast<gsys::ModelEnum::RenderViewOption>(0), true, -1);

            mAttributeFlags.reset(Attribute::OcclusionQuery);
            mAttributeFlags.reset(Attribute::ViewFrustrumCulling);
            mAttributeFlags.reset(Attribute::LodCalculation);

            *mUnitBoundPtr =
                sead::Vector4f(sead::Vector3f::zero.x, sead::Vector3f::zero.y,
                               sead::Vector3f::zero.z, 125.0f * sead::numbers::sqrt2_v<f32>);

            auto* render_unit = getModelRenderUnit(0);
            render_unit->setPassPriority((render_unit->getPassPriority() & 0xfc3fffff) | 0x3800000);
            render_unit = getModelRenderUnit(0);
            render_unit->setPassPriority((render_unit->getPassPriority() & 0xffc0ffff) | 0x300000);

            setDebugTag("クラスター");

            gsys::Model::CreateArg create_arg;
            create_arg.mModelUnitNum = 1;
            create_arg.mNumViews = arg.mScene->getNumViews();
            mModel = gsys::Model::create_("clustered", create_arg, cluster_heap);
            mModel = gsys::Model::postCreateModel_(mModel, nullptr, cluster_heap, true);
            mModel->setCalcWeight(1, true);
            mModel->pushBack(this, false, cluster_heap);
            mModel->bind(arg.mScene);
        }

        mThreadPriority = arg.mThreadPriority == -1 ? 0x14 : arg.mThreadPriority;
        mThreadHeap = sead::ExpHeap::create(0, "ClusteredRendererWorkerThreadHeap", cluster_heap, 8,
                                            sead::Heap::cHeapDirection_Forward, false);
        startThread();
        mThreadHeap->adjust();

        mGPUMemBlock.allocBuffer_(0x200000, cluster_heap, 0x100, agl::MemoryAttribute::CpuUncached);
        const agl::GPUMemAddrBase gpu_addr(mGPUMemBlock, 0);
        u8* gpu_base = gpu_addr.getAlignmentAddress();

        constexpr s32 cUniformBlockSize = 0x100;
        constexpr s32 cUniformBlockNum = 0x200000 / cUniformBlockSize;
        for (s32 i = 0; i < cUniformBlockNum - 1; ++i)
            *reinterpret_cast<void**>(gpu_base + i * cUniformBlockSize) =
                gpu_base + (i + 1) * cUniformBlockSize;
        *reinterpret_cast<void**>(gpu_base + (cUniformBlockNum - 1) * cUniformBlockSize) = nullptr;
        mUniformBlockPool.mFree = gpu_base;
        mUniformBlockPool.mBase = gpu_base;

        u8* display_list_base = static_cast<u8*>(cluster_heap->tryAlloc(0x90ea0, 4));
        constexpr s32 cDisplayListBlockSize = 0x728;
        constexpr s32 cDisplayListBlockNum = 0x90ea0 / cDisplayListBlockSize;
        for (s32 i = 0; i < cDisplayListBlockNum - 1; ++i)
            *reinterpret_cast<void**>(display_list_base + i * cDisplayListBlockSize) =
                display_list_base + (i + 1) * cDisplayListBlockSize;
        *reinterpret_cast<void**>(display_list_base +
                                  (cDisplayListBlockNum - 1) * cDisplayListBlockSize) = nullptr;
        mDisplayListPool.mFree = display_list_base;
        mDisplayListPool.mBase = display_list_base;

        auto* dl_block = new (cluster_heap, 8) agl::GPUMemBlock<unsigned char>;
        dl_block->allocBuffer_(0x40000, cluster_heap, 4, agl::MemoryAttribute::CommandMemory);
        mGPUMemAddr = agl::GPUMemAddrBase(*dl_block, 0);

        mDLHeapSize = arg.mDLHeapSize;
        cluster_heap->adjust();
        mHeap = cluster_heap;

        if (arg.mDLHeap != nullptr) {
            const auto lock = sead::makeScopedLock(mCS2);
            if (!(mFlags & 0x40000)) {
                if (arg.mDLHeapSize == 0) {
                    mFlags &= ~0x20000;
                    mDLHeap = arg.mDLHeap;
                } else {
                    mDLHeap = sead::ExpHeap::create(mDLHeapSize, "act::ClusteredRenderer - DL Heap",
                                                    arg.mDLHeap, 8,
                                                    sead::Heap::cHeapDirection_Forward, false);
                    mFlags |= 0x20000;
                }
                mFlags |= 0x40000;
            }
        }
    }

    if ((mFlags & 0xa) == 2) {
        sead::FixedSafeString<256> path;
        res::LoadRequest request;

        const char* cluster_type = "Clustering";
        if (ActorDebug::instance() &&
            ActorDebug::instance()->hasFlag(ActorDebug::Flag::LoadPastAssets)) {
            cluster_type = "ClusteringPast";
        }

        path.format("%s/%s_%s.%s", "Map", mName.cstr(), cluster_type, "blwp");

        request.mRequester = "act::ClusteredRenderer";
        request.mLaneId = 2;
        request.mIsOnDemandLoad = true;
        mClusterData->handles[0]->requestLoad(path, &request, nullptr);

        LoadEntry* entry = mFreeList;
        if (entry != nullptr)
            mFreeList = entry->next;

        entry->next = nullptr;
        entry->handle = nullptr;
        entry->status = 0;
        entry->mFlags = 0;
        entry->node = {};
        mLoadList.pushBack(&entry->node);

        entry->cluster = mClusterData->active[0];
        entry->handle = mClusterData->handles[0];
        entry->status = mCounterC38;
        mFlags |= 4;
    }

    mFlags |= 0x30;
}

// NON_MATCHING: codegen only. The same strings are built with the same format specifiers and the
// same resource request and list entry are produced; only register allocation, stack slot
// assignment and instruction scheduling differ.
void ClusteredRenderer::loadX(ClusterData* container, u32 id) {
    Cluster* cluster = container->active[id];
    res::Handle* handle = container->handles[id];

    static constexpr s32 sClusterOffsets[4][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};
    const s32 x = mTileX + sClusterOffsets[id][0];
    const s32 y = mTileY + sClusterOffsets[id][1];
    const s32 c = (x >> 1) + 0x41;

    sead::FixedSafeString<32> name1 = sead::FormatFixedSafeString<32>("%c-%d", c, (y >> 1) + 1);
    sead::FixedSafeString<32> name2 =
        sead::FormatFixedSafeString<32>("%c-%d.%d%d", c, (y >> 1) + 1, x & 1, y & 1);

    sead::FixedSafeString<256> path;

    const char* cluster_type = "Clustering";
    if (ActorDebug::instance() && ActorDebug::instance()->hasFlag(ActorDebug::Flag::LoadPastAssets))
        cluster_type = "ClusteringPast";

    path.format("%s/%s/%s/%s_%s.%s", "Map", mName.cstr(), name1.cstr(), name2.cstr(), cluster_type,
                "blwp");

    res::LoadRequest request;
    request.mRequester = "act::ClusteredRenderer";
    request.mLaneId = 2;
    request.mIsOnDemandLoad = true;
    if (ksys::aoc::Manager::instance())
        request.mAocFileDevice = ksys::aoc::Manager::instance()->getFileDeviceForMapFile(path);

    handle->requestLoad(path, &request, nullptr);

    LoadEntry* entry = nullptr;
    if (static_cast<s32>(mLoadList.size()) < static_cast<s32>(mLoadCapacity)) {
        entry = static_cast<LoadEntry*>(mFreeList);
        if (entry)
            mFreeList = entry->next;

        entry->next = nullptr;
        entry->handle = nullptr;
        entry->status = 0;
        entry->mFlags = 0;
        entry->node = {};
        mLoadList.pushBack(&entry->node);
    }

    entry->cluster = cluster;
    entry->handle = handle;
    entry->status = mCounterC38;

    cluster->cellX = x;
    cluster->cellY = y;
    cluster->offsetX = (x - 10) * 500.0f;
    cluster->offsetY = (y - 8) * 500.0f;
    cluster->mLoadRequested = 1;
    cluster->mFlags = 0;
    cluster->status = 2;
}

}  // namespace ksys::act
