#include "gsys/gsysLightProbeMgr.h"

#include <basis/seadNew.h>
#include <gsys/gsysShaderHolder.h>
#include <lght/aglLocalLightMapObj.h>
#include <math/seadMathCalcCommon.h>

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

bool LightProbeMgr::updateObj(agl::lght::LocalLightMapObj* obj) const {
    sead::SafeArray<f32, 27> sh;

    // Without probe data the object just gets a black spherical harmonics set.
    if (!mEnable.ref()) {
        agl::lght::SHUtil::fillZero(&sh);
        obj->setSHFloatArray(0, sh.getBufferPtr(), 27);
        return false;
    }

    const bool valid = getInterpolatedSH_(&sh, obj->getPosition(), mSHInterpMode);

    sead::Color4f color = mColor.ref();
    color *= mIntensity.ref();
    obj->setSHColor(color);

    if (!valid)
        agl::lght::SHUtil::fillZero(&sh);

    obj->setSHFloatArray(0, sh.getBufferPtr(), 27);
    return valid;
}

}  // namespace gsys
