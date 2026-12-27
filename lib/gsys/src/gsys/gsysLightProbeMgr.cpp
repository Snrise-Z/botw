#include "gsys/gsysLightProbeMgr.h"

#include <cstring>

#include <basis/seadNew.h>
#include <gsys/gsysShaderHolder.h>
#include <lght/aglLocalLightMapObj.h>
#include <math/seadMathCalcCommon.h>
#include <utility/aglPrimitiveShape.h>

namespace gsys {

// NON_MATCHING: the original stores the base Parameter vtable before the ParameterBuffer vtable
// and zeroes the buffer pointer and size with separate stores; value-initializing the buffer folds
// those stores together (lib/agl's ParameterBuffer constructor does not zero those fields).
LightProbeMgr::SHDataBuffer::SHDataBuffer()
    : mType(0, "type", this), mMaxShDataNum(0, "max_sh_data_num", this),
      mUsedDataNum(0, "used_data_num", this), mPerProbeFloatNum(27, "per_probe_float_num", this),
      mDataBuffer() {
    mDataBuffer.init(nullptr, "data_buffer", this);
}

// NON_MATCHING: see SHDataBuffer::SHDataBuffer.
LightProbeMgr::SHIndexBuffer::SHIndexBuffer()
    : mType(0, "type", this), mUsedIndexNum(0, "used_index_num", this),
      mMaxIndexNum(0, "max_index_num", this), mIndexBuffer() {
    mIndexBuffer.init(nullptr, "index_buffer", this);
}

// NON_MATCHING: the original frees the buffer through the parameter buffer's virtual buffer
// accessor; going through the base reference reproduces that call, but lib/agl's freeBuffer then
// re-checks the flag, adding one extra store/branch.
LightProbeMgr::SHDataBuffer::~SHDataBuffer() {
    mUsedDataNum = 0;

    agl::utl::ParameterBase& buffer = mDataBuffer;
    if (buffer.isBinaryInternalBuffer())
        mDataBuffer.freeBuffer();
}

// NON_MATCHING: see SHDataBuffer::~SHDataBuffer.
LightProbeMgr::SHIndexBuffer::~SHIndexBuffer() {
    mType = 0;
    mUsedIndexNum = 0;
    mMaxIndexNum = 0;

    agl::utl::ParameterBase& buffer = mIndexBuffer;
    if (buffer.isBinaryInternalBuffer())
        mIndexBuffer.freeBuffer();
}

LightProbeMgr::Grid::Grid()
    : mAabbMinPos(sead::Vector3f::zero, "aabb_min_pos", this),
      mAabbMaxPos(sead::Vector3f::zero, "aabb_max_pos", this),
      mVoxelStepPos(sead::Vector3f(100.0f, 100.0f, 100.0f), "voxel_step_pos", this),
      mNumVoxels(sead::Vector3f::zero) {}

LightProbeMgr::Grid::~Grid() = default;

void LightProbeMgr::Grid::setup() {
    const sead::Vector3f& min = mAabbMinPos.ref();
    const sead::Vector3f& max = mAabbMaxPos.ref();
    const sead::Vector3f& step = mVoxelStepPos.ref();

    mNumVoxels = sead::Vector3f(sead::Mathf::ceil((max.x - min.x) / step.x),
                                sead::Mathf::ceil((max.y - min.y) / step.y),
                                sead::Mathf::ceil((max.z - min.z) / step.z));

    mBoundBox.setUndef();
    mBoundBox.addPoint(min);
    mBoundBox.addPoint(max);
}

// Each voxel owns eight corner probe indices. Unset corners are stored as -10 and disabled
// corners as -11 so that the baking tool can flag half-finished volumes.
static constexpr s32 cVoxelStateUnset = -10;
static constexpr s32 cVoxelStateDisabled = -11;
static constexpr u32 cVoxelIndexMask = 0x1fffffff;

// The number of spherical harmonics coefficients of one probe, i.e. the stride of the data buffers.
static constexpr u32 cSHCoeffNum = 27;
// One probe of every 16-bit index buffer entry is packed per 32-bit word.
static constexpr u32 cPackedProbeNum = 2;
// The debug drawer keeps one cache row of 256 voxels per probe volume.
static constexpr int cVoxelCacheEntryNum = 256;

LightProbeMgr::BoxProbeVolume::BoxProbeVolume()
    : mIndex(0, "index", &mParamObj), mName("null"), mType(0, "type", &mParamObj) {
    addObj(&mParamObj, "param_obj");
    addObj(&mGrid, "grid");
    addObj(&mShIndexBuffer, "sh_index_buffer");
    addObj(&mShDataBuffer, "sh_data_buffer");
}

// NON_MATCHING: the destructor releases the two parameter buffers before the member destructors
// run, so both sequences are present (as in the original); this build's inlined ParameterBuffer
// accessors additionally re-check the allocation flag, which accounts for the remaining encoded
// differences.
LightProbeMgr::BoxProbeVolume::~BoxProbeVolume() {
    mShIndexBuffer.mType = 0;
    mShIndexBuffer.mUsedIndexNum = 0;
    mShIndexBuffer.mMaxIndexNum = 0;
    {
        agl::utl::ParameterBase& buffer = mShIndexBuffer.mIndexBuffer;
        if (buffer.isBinaryInternalBuffer())
            mShIndexBuffer.mIndexBuffer.freeBuffer();
    }

    mShDataBuffer.mUsedDataNum = 0;
    {
        agl::utl::ParameterBase& buffer = mShDataBuffer.mDataBuffer;
        if (buffer.isBinaryInternalBuffer())
            mShDataBuffer.mDataBuffer.freeBuffer();
    }
}

// NON_MATCHING: the original rematerialises each corner address from the voxel index while this
// build keeps one base pointer and reaches the later corners with fixed offsets, and it selects
// both sentinel thresholds before branching while here the comparisons are folded into immediate
// forms; the loads performed and the states returned are identical.
s32 LightProbeMgr::BoxProbeVolume::getVoxelState(u32 index) const {
    const u32* indexBuffer = mShIndexBuffer.mIndexBuffer.ref();

    if (mShIndexBuffer.mType.ref() == 1) {
        // The 16-bit format stores the eight corner indices of a voxel as four packed 32-bit words.
        const u16* corners16 = reinterpret_cast<const u16*>(indexBuffer);
        const u32* corners32 = indexBuffer;
        const u32 voxel = index & cVoxelIndexMask;
        for (u32 i = 0; i < 4; ++i) {
            const u16 low = corners16[voxel * 8 + i * 2];
            if (low == static_cast<u16>(cVoxelStateUnset))
                return -3;
            if (low == static_cast<u16>(cVoxelStateDisabled))
                return -2;
            const u16 high = static_cast<u16>(corners32[voxel * 4 + i] >> 16);
            if (high == static_cast<u16>(cVoxelStateUnset))
                return -3;
            if (high == static_cast<u16>(cVoxelStateDisabled))
                return -2;
        }
        return 0;
    }

    const u32* corners = indexBuffer;
    for (u32 i = 0; i < 8; ++i) {
        const u32 corner = corners[index * 8 + i];
        if (corner == static_cast<u32>(cVoxelStateUnset))
            return -3;
        if (corner == static_cast<u32>(cVoxelStateDisabled))
            return -2;
    }
    return 0;
}

LightProbeMgr::DebugProbeInterp::~DebugProbeInterp() = default;

void LightProbeMgr::DebugProbeInterp::initialize(sead::Heap* heap) {
    if (!heap)
        return;

    mPosBlock.startDeclare(1, heap);
    mPosBlock.declare_(agl::UniformBlock::Type_Mat44, 1, 0, 1);

    mShBlock.startDeclare(1, heap);
    mShBlock.declare_(agl::UniformBlock::Type_Mat44, 7, 0, 1);

    mPosBlock.create(heap, 1, 1);
    mShBlock.create(heap, 1, 1);
}

// NON_MATCHING: the original clears each cache row with its own store loop that is unrolled eight
// times; plain row clears are coalesced into a single memset by this build and it does not unroll
// as far, so the rows are cleared through volatile pointers with explicit unroll hints, which
// reproduces the per-row store loops of the original.
LightProbeMgr::DebugProbeDrawer::DebugProbeDrawer() {
#pragma clang loop unroll_count(16)
    for (s32 i = 0; i < 16; ++i) {
        volatile s32* const row = mVoxelIndexCache[i].getBufferPtr();
#pragma clang loop unroll_count(8)
        for (s32 j = 0; j < 256; ++j)
            row[j] = 0;
    }
#pragma clang loop unroll_count(16)
    for (s32 i = 0; i < 16; ++i) {
        volatile s32* const row = mVoxelCacheStamp[i].getBufferPtr();
#pragma clang loop unroll_count(8)
        for (s32 j = 0; j < 256; ++j)
            row[j] = 0;
    }
}

LightProbeMgr::DebugProbeDrawer::~DebugProbeDrawer() {
    finalize();
}

// NON_MATCHING: The view constructor loop advances its pointer before decrementing the count.
void LightProbeMgr::DebugProbeDrawer::initialize(u32 num, sead::Heap* heap) {
    mHeap = heap;
    const s32 view_count = s32(num);
    if (view_count > 0) {
        if (auto* blocks = new (mHeap, 8, std::nothrow) ViewBlock[view_count]) {
            mNumViewBlocks = num;
            mViewBlocks = blocks;
        }
    }
    setUpShader_(mHeap);

    const auto& sphere = agl::utl::PrimitiveShape::instance()->getSphereVtxBuffer();
    mVertexAttribute.create(1, mHeap);
    mVertexAttribute.setVertexStream(0, &sphere, 0);
    mVertexAttribute.setVertexStream(1, &sphere, 1);
    mVertexAttribute.setUp();

    mSH.fillZero();
    mInterp.initialize(mHeap);
}

// NON_MATCHING: the loop counter stays in a 32-bit register here (the original keeps it 64-bit) and
// the pointer advance is scheduled before the decrement.
void LightProbeMgr::DebugProbeDrawer::finalize() {
    mProbeNum = 0;
    mNumProbeBlocks = 1;

    ViewBlock* block = mViewBlocks;
    for (u32 i = mNumViewBlocks; i != 0; --i, ++block)
        block->mBlock.destroy();
    mInterp.mPosBlock.destroy();
    mInterp.mShBlock.destroy();

    mShaderPrograms.freeBuffer();
    mVertexAttribute.destroy();

    delete[] mViewBlocks;
    mViewBlocks = nullptr;
    mNumViewBlocks = 0;

    clearProbeUB();
}

// NON_MATCHING: the inlined ShaderProgramArchive::getShaderProgram range test is signed here and
// unsigned in the original, and the block loop keeps its index instead of walking a pointer.
void LightProbeMgr::DebugProbeDrawer::setUpShader_(sead::Heap* heap) {
    mShaderPrograms.tryAllocBuffer(3, heap);

    agl::ShaderProgramArchive& archive = ShaderHolder::instance()->getArchive();
    mShaderPrograms[0] = archive.getShaderProgram(10);
    mShaderPrograms[1] = archive.getShaderProgram(11);
    mShaderPrograms[2] = archive.getShaderProgram(13);

    for (u32 i = 0; i < mNumViewBlocks; ++i) {
        agl::UniformBlock& block = mViewBlocks[i].mBlock;
        if (i == 0) {
            block.startDeclare(2, heap);
            block.declare_(agl::UniformBlock::Type_Mat44, 4, 0, 1);
            block.declare_(agl::UniformBlock::Type_Mat44, 3, 0, 1);
        } else {
            block.declare(mViewBlocks[0].mBlock);
        }
        block.create(heap, 1, 1);
    }
}

void LightProbeMgr::DebugProbeDrawer::createProbeUB_(int num, sead::Heap* heap) {
    mProbeBlocks.tryAllocBuffer(mNumProbeBlocks, heap);
    mProbeShBlocks.tryAllocBuffer(mNumProbeBlocks, heap);

    heap->getFreeSize();

    for (u32 i = 0; i < mNumProbeBlocks; ++i) {
        if (i == 0) {
            mProbeBlocks[i].startDeclare(1, heap);
            mProbeBlocks[i].declare_(agl::UniformBlock::Type_Mat44, 512, 0, 1);
        } else {
            mProbeBlocks[i].declare(mProbeBlocks[0]);
        }
        mProbeBlocks[i].create(heap, 1, 1);
    }

    heap->getFreeSize();

    for (u32 i = 0; i < mNumProbeBlocks; ++i) {
        if (i == 0) {
            mProbeShBlocks[i].startDeclare(1, heap);
            mProbeShBlocks[i].declare_(agl::UniformBlock::Type_Mat44, 3584, 0, 1);
        } else {
            mProbeShBlocks[i].declare(mProbeShBlocks[0]);
        }
        mProbeShBlocks[i].create(heap, 1, 1);
    }

    heap->getFreeSize();
}

LightProbeMgr::ProbeVolumeMgr::InitArg::~InitArg() = default;

LightProbeMgr::ProbeVolumeMgr::ProbeVolumeMgr()
    : IParameterIO("glpbd", 0), mVersion(1, "version", &mParamObj),
      mDirLightIndirect(1.0f, "dir_light_indirect", &mParamObj),
      mPointLightIndirect(1.0f, "point_light_indirect", &mParamObj),
      mSpotLightIndirect(1.0f, "spot_light_indirect", &mParamObj),
      mEmissionScale(1.0f, "emission_scale", &mParamObj),
      mUsedBoxNum(0, "used_box_num", &mParamObj) {}

LightProbeMgr::ProbeVolumeMgr::~ProbeVolumeMgr() {
    finalize();
}

bool LightProbeMgr::ProbeVolumeMgr::preWrite_() const {
    return true;
}

void LightProbeMgr::ProbeVolumeMgr::postWrite_() const {}

bool LightProbeMgr::ProbeVolumeMgr::preRead_() {
    clearList();
    clearObj();
    addParameters(0x10, false, nullptr);

    if (mDebugProbeDrawer) {
        mDebugProbeDrawer->mSavedProbeNum = mDebugProbeDrawer->mProbeNum;
        mDebugProbeDrawer->mProbeNum = 0;
    }

    mReadWriteLock.writeLock();
    return true;
}

// NON_MATCHING: createProbeUB_ ignores its block count argument, so the original call site leaves
// the argument register untouched while this build materialises the count into it; the two loop
// counter initialisations are also scheduled in the opposite order.
void LightProbeMgr::ProbeVolumeMgr::postRead_() {
    mRootGrid.setup();

    for (u32 i = 0; i < mUsedBoxNum.ref(); ++i)
        mBoxes[i].mGrid.setup();

    mReadWriteLock.writeUnlock();

    ++mGeneration;

    if (!mDebugProbeDrawer)
        return;

    mDebugProbeDrawer->mLightProbeMgr = mLightProbeMgr;

    const u32 probe_num = mDebugProbeDrawer->mSavedProbeNum;
    if (probe_num == 0)
        return;

    mDebugProbeDrawer->clearProbeUB();

    DebugProbeDrawer* const drawer = mDebugProbeDrawer;
    drawer->mProbeVolumeMgr = drawer->mLightProbeMgr->mProbeVolumeMgr;

    // The debug draw shaders see the probes through uniform blocks of 512 probes each.
    const ProbeVolumeMgr* const mgr = drawer->mProbeVolumeMgr;
    u32 max_used_index = 0;
    for (u32 i = 0; i != mgr->mUsedBoxNum.ref(); ++i) {
        const u32 used_index_num = mgr->mBoxes[i].mShIndexBuffer.mUsedIndexNum.ref();
        max_used_index = sead::Mathu::max(used_index_num, max_used_index);
    }

    drawer->mNumProbeBlocks = sead::Mathf::floor(static_cast<f32>(max_used_index) / 512.0f) + 1;
    drawer->createProbeUB_(drawer->mNumProbeBlocks, drawer->mHeap);

    for (u32 i = 0; i < 16; ++i)
        drawer->mVolumeCacheId[i] = -1;

    for (u32 i = 0; i < 16; ++i) {
        for (u32 j = 0; j < 256; ++j) {
            drawer->mVoxelIndexCache[i][j] = -1;
            drawer->mVoxelCacheStamp[i][j] = 0;
        }
    }

    drawer->mHasProbeUB = true;
    mDebugProbeDrawer->mProbeNum = probe_num;
}

// NON_MATCHING: the allocation flag is read directly instead of dispatching through the virtual
// isBinaryInternalBuffer(), and the box cursor is rematerialised instead of being kept in a
// register; the buffers freed and the fields cleared are identical.
void LightProbeMgr::ProbeVolumeMgr::finalize() {
    for (u32 i = 0; i < u32(mBoxes.size()); ++i) {
        BoxProbeVolume& box = mBoxes[i];
        box.mShIndexBuffer.mType = 0;
        if (box.mShIndexBuffer.mIndexBuffer.isBinaryInternalBuffer())
            box.mShIndexBuffer.mIndexBuffer.freeBuffer();
        box.mShIndexBuffer.mUsedIndexNum = 0;
        box.mShIndexBuffer.mMaxIndexNum = 0;
        if (box.mShDataBuffer.mDataBuffer.isBinaryInternalBuffer())
            box.mShDataBuffer.mDataBuffer.freeBuffer();
        box.mShDataBuffer.mUsedDataNum = 0;
    }

    mBoxes.freeBuffer();
}

// NON_MATCHING: the entry-pool size and the free-list cursors are rematerialised instead of being
// kept live across the loop, and the ascending-order float comparison uses a different branch form,
// so a few instructions are scheduled differently; the parameters and objects registered are
// otherwise identical.
void LightProbeMgr::ProbeVolumeMgr::addParameters(u32 num, bool enabled, sead::Heap* heap) {
    addObj(&mRootGrid, "root_grid");
    addObj(&mParamObj, "param_obj");

    EntryList list;
    Entry* free = nullptr;
    Entry* pool = nullptr;
    u32 poolCount = 0;
    if (heap && enabled) {
        if (num >= 1) {
            pool = reinterpret_cast<Entry*>(sead::AllocBuffer(num * sizeof(Entry), heap, 8));
            if (pool) {
                free = pool;
                for (u32 i = 0; i < num - 1; ++i)
                    pool[i].nextFree() = &pool[i + 1];
                pool[num - 1].nextFree() = nullptr;
                poolCount = num;
            }
        }

        s32 count = 0;
        for (u32 i = 0; i < num; ++i) {
            if (count < static_cast<s32>(poolCount)) {
                Entry* entry = free;
                free = free->nextFree();
                entry->mBox = &mBoxes[i];
                entry->mListNode = sead::ListNode();
                list.pushBack(&entry->mListNode);
                ++count;
            }
        }

        auto* const sentinel = reinterpret_cast<sead::ListNode*>(&list);
        if (count > 1) {
            for (sead::ListNode* node = list.nth(1); node != sentinel;) {
                sead::ListNode* next = node->next();
                sead::ListNode* prev = node->prev();

                if (Entry::fromNode(prev)->mBox->mGrid.mVoxelStepPos->x >
                    Entry::fromNode(node)->mBox->mGrid.mVoxelStepPos->x) {
                    sead::ListNode* pos = prev->prev();
                    while (pos != sentinel &&
                           Entry::fromNode(pos)->mBox->mGrid.mVoxelStepPos->x >
                               Entry::fromNode(node)->mBox->mGrid.mVoxelStepPos->x)
                        pos = pos->prev();

                    list.erase(node);
                    list.insertAfter(pos, node);
                }

                node = next;
            }
        }

        u32 index = 0;
        for (sead::ListNode* node = sentinel->next(); node != sentinel;) {
            Entry* entry = Entry::fromNode(node);
            entry->mBox->mIndex = index;
            entry->mBox->mName.format("b_%d", index);
            node = node->next();
            ++index;
        }

        while (count > 0) {
            sead::ListNode* node = sentinel->next();
            list.erase(node);
            Entry* entry = Entry::fromNode(node);
            entry->nextFree() = free;
            free = entry;
            --count;
        }

        if (pool)
            operator delete[](pool);

        poolCount = 0;
        free = nullptr;
        pool = nullptr;
    }

    for (u32 i = 0; i < num; ++i) {
        for (u32 j = 0; j < num; ++j) {
            BoxProbeVolume& box = mBoxes[j];
            if (box.mIndex.ref() != i)
                continue;

            addList(&box, box.mName.cstr());
            box.clearObj();
            box.clearList();
            box.addObj(&box.mParamObj, "param_obj");
            box.addObj(&box.mGrid, "grid");
            box.addObj(&box.mShIndexBuffer, "sh_index_buffer");
            box.addObj(&box.mShDataBuffer, "sh_data_buffer");
            break;
        }
    }
}

bool LightProbeMgr::ProbeVolumeMgr::initialize(const InitArg& arg, sead::Heap* heap, sead::Heap*,
                                               LightProbeMgr* mgr) {
    const u32 num = arg.mNumBoxes;

    if (num >= 1)
        mBoxes.tryAllocBuffer(num, heap);

    for (u32 i = 0; i < arg.mNumBoxes; ++i) {
        BoxProbeVolume& box = mBoxes[i];
        box.mIndex = i;
        box.mName.format("b_%d", i);
    }

    mUsedBoxNum = arg.mNumBoxes;

    mRootGrid.mAabbMinPos->x = arg.mAabbMin.x;
    mRootGrid.mAabbMinPos->y = arg.mAabbMin.y;
    mRootGrid.mAabbMinPos->z = arg.mAabbMin.z;
    mRootGrid.mAabbMaxPos->x = arg.mAabbMax.x;
    mRootGrid.mAabbMaxPos->y = arg.mAabbMax.y;
    mRootGrid.mAabbMaxPos->z = arg.mAabbMax.z;
    mRootGrid.mVoxelStepPos->x = arg.mVoxelStep.x;
    mRootGrid.mVoxelStepPos->y = arg.mVoxelStep.y;
    mRootGrid.mVoxelStepPos->z = arg.mVoxelStep.z;

    bool valid = false;
    if (mRootGrid.mAabbMinPos->x < mRootGrid.mAabbMaxPos->x) {
        if (mRootGrid.mAabbMinPos->y < mRootGrid.mAabbMaxPos->y) {
            if (mRootGrid.mAabbMinPos->z < mRootGrid.mAabbMaxPos->z) {
                mRootGrid.setup();
                valid = true;
            }
        }
    }

    if (mgr) {
        mLightProbeMgr = mgr;
        mDebugProbeDrawer = mgr->mDebugProbeDrawer;
    } else {
        mLightProbeMgr = nullptr;
        mDebugProbeDrawer = nullptr;
    }

    return valid;
}

namespace {

/// Copies the 27 coefficients of probe \a corner of \a box into \a dst. A volume's index buffer
/// either holds plain 32-bit probe indices or packed 16-bit ones.
void copyProbeSH(sead::SafeArray<f32, 27>* dst, const LightProbeMgr::BoxProbeVolume* box,
                 u32 corner) {
    const u32* index_buffer = box->mShIndexBuffer.mIndexBuffer.ref();

    u32 probe;
    if (box->mShIndexBuffer.mType.ref() == 1)
        probe = reinterpret_cast<const u16*>(index_buffer)[corner];
    else
        probe = index_buffer[corner];

    // Unset and disabled corners are stored as -10 and -11 in the index buffer; a packed 16-bit
    // entry holds them as 0xfff5.
    const u32 sentinel = box->mShIndexBuffer.mType.ref() == 1 ?
                             static_cast<u32>(static_cast<u16>(cVoxelStateDisabled)) :
                             static_cast<u32>(cVoxelStateDisabled);
    if (probe < sentinel)
        memcpy(dst->getBufferPtr(), box->mShDataBuffer.mDataBuffer.ref() + probe * cSHCoeffNum,
               box->mShDataBuffer.mPerProbeFloatNum.ref() * sizeof(f32));
}

}  // namespace

LightProbeMgr::LightProbeMgr()
    : IParameterIO("glpbm", 0), mRootObj(), mEnable(false, "enable", "有効", &mRootObj),
      mIntensity(1.0f, "intensity", "インテンシティ", &mRootObj),
      mColor(sead::Color4f::cWhite, "color", "カラー", &mRootObj),
      mPosDistThre(2.0f, "pos_dist_thre", "プローブを更新しない移動距離の閾値", &mRootObj) {
    addObj(&mRootObj, "lprb");
}

LightProbeMgr::~LightProbeMgr() = default;

void LightProbeMgr::calc() {
    mSHDataDirty = false;
}

void LightProbeMgr::calcView(u32, const sead::Matrix44f&, const sead::Matrix34f&) {}

void LightProbeMgr::calcGPU() {}

void LightProbeMgr::calcGPU(u32) {}

void LightProbeMgr::drawDebug(agl::DrawContext*, int) const {}

void LightProbeMgr::initialize(const InitArg& arg, sead::Heap* heap, sead::Heap* hio_heap) {
    mProbeVolumeMgr = new (heap) ProbeVolumeMgr();
    mDebugProbeDrawer = hio_heap ? new (hio_heap) DebugProbeDrawer() : nullptr;

    ProbeVolumeMgr::InitArg pv_arg;
    mProbeVolumeMgr->initialize(pv_arg, heap, hio_heap, this);

    if (mDebugProbeDrawer)
        mDebugProbeDrawer->initialize(arg.mNumViews, hio_heap);
}

void LightProbeMgr::cleanup() {
    if (mDebugProbeDrawer) {
        delete mDebugProbeDrawer;
        mDebugProbeDrawer = nullptr;
    }

    if (mProbeVolumeMgr)
        mProbeVolumeMgr->finalize();
}

bool LightProbeMgr::updateObj(agl::lght::LocalLightMapObj* obj) const {
    // The coefficients are always filled before they are read, so the SH default constructor's
    // zero fill is skipped, as it is in the original.
    alignas(agl::lght::SH) u8 sh_storage[sizeof(agl::lght::SH)];
    agl::lght::SH& sh = *reinterpret_cast<agl::lght::SH*>(sh_storage);

    if (!mEnable.ref()) {
        sh.fillZero();
        obj->setSHFloatArray(0, sh.mCoeffs.getBufferPtr(), cSHCoeffNum);
        return false;
    }

    const bool valid = getInterpolatedSH_(&sh.mCoeffs, obj->getPosition(), mInterpolationMode);

    sead::Color4f color = mColor.ref();
    color *= mIntensity.ref();
    obj->setSHColor(color);

    if (!valid)
        sh.fillZero();

    obj->setSHFloatArray(0, sh.mCoeffs.getBufferPtr(), cSHCoeffNum);
    return valid;
}

void LightProbeMgr::updateVoxelCache_(int box_index, u32 voxel_index) const {
    DebugProbeDrawer* const drawer = mDebugProbeDrawer;
    if (!drawer || drawer->mProbeNum != 4)
        return;

    // The drawer only keeps a cache row for the first 16 volumes.
    const int volume_index = box_index < 16 ? box_index : 0;
    s32* const voxel_indices = drawer->mVoxelIndexCache[volume_index].getBufferPtr();
    s32* const cache_stamps = drawer->mVoxelCacheStamp[volume_index].getBufferPtr();

    s32 slot = -1;
    for (s32 i = 0; i < cVoxelCacheEntryNum; ++i) {
        if (voxel_indices[i] == static_cast<s32>(voxel_index)) {
            slot = i;
            break;
        }
    }

    if (slot < 0) {
        for (s32 i = 0; i < cVoxelCacheEntryNum; ++i) {
            if (voxel_indices[i] < 0) {
                voxel_indices[i] = static_cast<s32>(voxel_index);
                slot = i;
                break;
            }
        }
    }

    if (slot >= 0)
        cache_stamps[slot] = drawer->mCacheStamp;
}

// NON_MATCHING: the root/volume bounds tests, the per-volume lookup dispatch and the debug colour
// selection perform the same operations on the same values, but this build keeps the manager and
// volume pointers live across the lookup calls (using two more callee-saved registers and a larger
// frame) and schedules the bound loads and comparisons differently.
bool LightProbeMgr::getInterpolatedSH_(sead::SafeArray<f32, 27>* out, const sead::Vector3f& pos,
                                       u32 mode) const {
    ProbeVolumeMgr* const mgr = mProbeVolumeMgr;
    const sead::Vector3f& root_min = mgr->mRootGrid.mAabbMinPos.ref();
    const sead::Vector3f& root_max = mgr->mRootGrid.mAabbMaxPos.ref();

    if (root_min.x >= root_max.x)
        return false;
    if (root_min.y >= root_max.y)
        return false;
    if (root_min.z >= root_max.z)
        return false;
    if (mgr->mUsedBoxNum.ref() == 0)
        return false;
    if (mgr->mBoxes.size() < 1)
        return false;

    if (pos.x < root_min.x || pos.x > root_max.x || pos.z < root_min.z || pos.z > root_max.z ||
        pos.y < root_min.y || pos.y > root_max.y) {
        DebugProbeDrawer* const drawer = mDebugProbeDrawer;
        if (!drawer || drawer->mProbeNum != 3)
            return false;

        agl::lght::SHUtil::setConstantColor(out, sead::Color4f::cBlue * drawer->mColorScale);
        return true;
    }

    mgr->mReadWriteLock.readLock();

    const u32 box_num = mgr->mUsedBoxNum.ref();
    bool found = false;
    u32 matched = 0;

    for (u32 i = 0; i < box_num; ++i) {
        const BoxProbeVolume* box = mgr->mBoxes.size() > i ? &mgr->mBoxes[i] : &mgr->mBoxes[0];

        if (box->mShIndexBuffer.mUsedIndexNum.ref() == 0 ||
            box->mShDataBuffer.mUsedDataNum.ref() == 0)
            continue;

        const sead::Vector3f& bmin = box->mGrid.mAabbMinPos.ref();
        const sead::Vector3f& bmax = box->mGrid.mAabbMaxPos.ref();
        if (bmin.x >= bmax.x || bmin.y >= bmax.y || bmin.z >= bmax.z)
            continue;
        if (pos.x < bmin.x || pos.x > bmax.x || pos.z < bmin.z || pos.z > bmax.z ||
            pos.y < bmin.y || pos.y > bmax.y)
            continue;

        s32 state;
        if (mode == 1)
            state = getSHTriLinear_(out, box, static_cast<int>(i), pos);
        else if (mode == 0)
            state = getSHNearest_(out, box, static_cast<int>(i), pos);
        else
            continue;

        if (state >= 0) {
            found = true;
            matched = i;
            break;
        }

        if (state == -2 && mStopOnDisabled)
            break;
    }

    if (found) {
        DebugProbeDrawer* const drawer = mDebugProbeDrawer;
        if (drawer && drawer->mProbeNum == 3) {
            // Colour the interpolated probe by the volume it came from so the debug drawer can
            // tell the volumes apart.
            sead::Color4f color(0.0f, 0.0f, 0.0f, 1.0f);
            if (box_num == 2)
                color = matched == 0 ? sead::Color4f::cGreen : sead::Color4f::cRed;
            else if (box_num == 1)
                color = sead::Color4f::cGreen;
            else if (matched == box_num - 1)
                color = sead::Color4f::cRed;
            else if (matched & 1)
                color = sead::Color4f::cGreen;
            else
                color = sead::Color4f::cYellow;

            agl::lght::SHUtil::setConstantColor(out, color * drawer->mColorScale);
        }
    }

    mgr->mReadWriteLock.readUnlock();
    return found;
}

// NON_MATCHING: the eight probes are fetched and combined with the same getLerp calls; this build
// only schedules the fetches and interpolations in a different order, uses unsigned index scales
// where the original uses signed ones, and allocates the interpolation temporaries to different
// registers and stack slots. The returned coefficients are identical.
s32 LightProbeMgr::getSHTriLinear_(sead::SafeArray<f32, 27>* out, const BoxProbeVolume* box,
                                   int box_index, const sead::Vector3f& pos) const {
    const s32 voxel = box->mGrid.getVoxelIndex(pos);
    if (voxel < 0)
        return -3;

    const s32 state = box->getVoxelState(static_cast<u32>(voxel));
    if (state != 0)
        return state;

    updateVoxelCache_(box_index, static_cast<u32>(voxel));

    const Grid& grid = box->mGrid;
    const sead::Vector3f& min = grid.mAabbMinPos.ref();
    const sead::Vector3f& step = grid.mVoxelStepPos.ref();

    const u32 voxel_u = static_cast<u32>(voxel);
    const s32 num_x = static_cast<s32>(grid.mNumVoxels.x);
    const u32 num_x_uint = static_cast<u32>(grid.mNumVoxels.x);
    const s32 num_xz = static_cast<s32>(grid.mNumVoxels.x * grid.mNumVoxels.z);
    const s32 y =
        sead::Mathf::floor(static_cast<f32>(voxel_u) / (grid.mNumVoxels.x * grid.mNumVoxels.z));
    const u32 rem = voxel_u - static_cast<u32>(num_xz) * (voxel_u / static_cast<u32>(num_xz));
    const s32 x = static_cast<s32>(rem) - (static_cast<s32>(rem) / num_x) * num_x;
    const s32 z = static_cast<s32>(rem / num_x_uint);

    const f32 x_frac = (pos.x - (min.x + step.x * x)) / step.x;
    const f32 y_frac = (pos.y - (min.y + step.y * y)) / step.y;
    const f32 z_frac = (pos.z - (min.z + step.z * z)) / step.z;

    const u32 base = voxel_u << 3;

    sead::SafeArray<f32, 27> probe_a;
    sead::SafeArray<f32, 27> probe_b;
    // x_interp0 and x_interp1 are reused for the z = 1 result and the y = 0, z = 1 pair.
    sead::SafeArray<f32, 27> x_interp0;
    sead::SafeArray<f32, 27> x_interp1;
    sead::SafeArray<f32, 27> z0;
    sead::SafeArray<f32, 27> x_interp11;

    copyProbeSH(&probe_a, box, base | 0);
    copyProbeSH(&probe_b, box, base | 1);
    agl::lght::SHUtil::getLerp(&x_interp0, probe_a, probe_b, x_frac);

    copyProbeSH(&probe_a, box, base | 4);
    copyProbeSH(&probe_b, box, base | 5);
    agl::lght::SHUtil::getLerp(&x_interp1, probe_a, probe_b, x_frac);

    agl::lght::SHUtil::getLerp(&z0, x_interp0, x_interp1, y_frac);

    copyProbeSH(&probe_a, box, base | 2);
    copyProbeSH(&probe_b, box, base | 3);
    agl::lght::SHUtil::getLerp(&x_interp1, probe_a, probe_b, x_frac);

    copyProbeSH(&probe_a, box, base | 6);
    copyProbeSH(&probe_b, box, base | 7);
    agl::lght::SHUtil::getLerp(&x_interp11, probe_a, probe_b, x_frac);

    agl::lght::SHUtil::getLerp(&x_interp0, x_interp1, x_interp11, y_frac);
    agl::lght::SHUtil::getLerp(out, z0, x_interp0, z_frac);
    return 0;
}

// NON_MATCHING: the nearest probe is looked up and copied with the same operations; this build
// only orders the voxel decomposition, the corner selection and the debug cache update differently
// and allocates them to different registers and stack slots. The copied coefficients are identical.
s32 LightProbeMgr::getSHNearest_(sead::SafeArray<f32, 27>* out, const BoxProbeVolume* box,
                                 int box_index, const sead::Vector3f& pos) const {
    const s32 voxel = box->mGrid.getVoxelIndex(pos);
    if (voxel < 0)
        return -3;

    const s32 state = box->getVoxelState(static_cast<u32>(voxel));
    if (state != 0)
        return state;

    const Grid& grid = box->mGrid;
    const sead::Vector3f& min = grid.mAabbMinPos.ref();
    const sead::Vector3f& step = grid.mVoxelStepPos.ref();

    const u32 voxel_u = static_cast<u32>(voxel);
    const s32 num_x = static_cast<s32>(grid.mNumVoxels.x);
    const u32 num_x_uint = static_cast<u32>(grid.mNumVoxels.x);
    const s32 num_xz = static_cast<s32>(grid.mNumVoxels.x * grid.mNumVoxels.z);
    const s32 y =
        sead::Mathf::floor(static_cast<f32>(voxel_u) / (grid.mNumVoxels.x * grid.mNumVoxels.z));
    const u32 rem = voxel_u - static_cast<u32>(num_xz) * (voxel_u / static_cast<u32>(num_xz));
    const s32 x = static_cast<s32>(rem) - (static_cast<s32>(rem) / num_x) * num_x;
    const s32 z = static_cast<s32>(rem / num_x_uint);

    const f32 y_frac = (pos.y - (min.y + step.y * y)) / step.y;
    const f32 x_frac = (pos.x - (min.x + step.x * x)) / step.x;
    const f32 z_frac = (pos.z - (min.z + step.z * z)) / step.z;

    const u32 corner = (voxel_u << 3) | (x_frac > 0.5f ? 1u : 0u) | (z_frac > 0.5f ? 2u : 0u) |
                       (y_frac > 0.5f ? 4u : 0u);

    const u32* index_buffer = box->mShIndexBuffer.mIndexBuffer.ref();
    u32 probe;
    if (box->mShIndexBuffer.mType.ref() == 1) {
        const u32 packed = index_buffer[corner / cPackedProbeNum];
        probe = x_frac > 0.5f ? (packed >> 16) : (packed & 0xffff);
    } else {
        probe = index_buffer[corner];
    }

    const u32 sentinel = box->mShIndexBuffer.mType.ref() == 1 ?
                             static_cast<u32>(static_cast<u16>(cVoxelStateDisabled)) :
                             static_cast<u32>(cVoxelStateDisabled);
    if (probe >= sentinel)
        return -3;

    updateVoxelCache_(box_index, voxel_u);

    memcpy(out->getBufferPtr(), box->mShDataBuffer.mDataBuffer.ref() + probe * cSHCoeffNum,
           box->mShDataBuffer.mPerProbeFloatNum.ref() * sizeof(f32));
    return 0;
}

s32 LightProbeMgr::Grid::getVoxelIndex(const sead::Vector3f& pos) const {
    const sead::Vector3f& min = mAabbMinPos.ref();
    const sead::Vector3f& max = mAabbMaxPos.ref();

    if (min.x <= pos.x && pos.x <= max.x && min.z <= pos.z && pos.z <= max.z && min.y <= pos.y &&
        pos.y <= max.y) {
        const sead::Vector3f& step = mVoxelStepPos.ref();
        const s32 x = sead::Mathf::floor((pos.x - min.x) / step.x);
        const s32 y = sead::Mathf::floor((pos.y - min.y) / step.y);
        const s32 z = sead::Mathf::floor((pos.z - min.z) / step.z);

        return static_cast<s32>(mNumVoxels.x * mNumVoxels.z * y + mNumVoxels.x * z + x);
    }

    return -1;
}

}  // namespace gsys
