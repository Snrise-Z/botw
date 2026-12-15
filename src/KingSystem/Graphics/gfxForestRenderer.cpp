#include "KingSystem/Graphics/gfxForestRenderer.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelEnum.h>
#include <gsys/gsysModelResource.h>
#include <gsys/gsysModelUnit.h>
#include <gsys/gsysModelUnitDrawArray.h>
#include <gsys/gsysParticleMgr.h>
#include <heap/seadExpHeap.h>
#include <prim/seadBitFlag.h>
#include <thread/seadThread.h>
#include <time/seadTickSpan.h>

#include "KingSystem/Effect/eftEffectModelMgr.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Effect/eftVfxSystemLayout.h"
#include "KingSystem/Graphics/gfxUkingModelRenderOptionsMgr.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Resource/resModelResource.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/Terrain/tera.h"
#include "KingSystem/Terrain/terrain.h"

namespace ksys::gfx {

// Flags that event overrides temporarily change to suppress the forest renderer.
static bool sSuppressForestRenderer = false;
static bool sAllowForestModelLoad = false;
static bool sSuppressForestDraw = false;

/// The heap that the graphics system uses to allocate the forest model units and their resources.
sead::Heap* sModelHeap;

/// The number of vertices submitted by the renderer; kept as the maximum across frames.
static u32 sNumVertices;

/// Model resource names, one per entry of mResHandles.
static const char* const sModelNames[25] = {
    "Obj_TreeBroadleaf_A",
    "Obj_TreeBroadleaf_B",
    "Obj_TreeConiferous",
    "Obj_TreeConiferous_C",
    "Obj_TreeConiferousSnow_A",
    "Obj_TreeWhiteBirch_A",
    "Obj_TreeMaple_A",
    "Obj_TreeGhost_A",
    "Obj_TreeDead_A",
    "Obj_TreeDeadLeaf_A",
    "Obj_TreeApple_A",
    "Obj_TreeTropical_A",
    "Obj_TreePalmJungle_A",
    "Obj_TreePalm_A",
    "Obj_TreeDragonblood_A-00",
    "Obj_TreeDragonblood_A-01",
    "Obj_TreeBaobab_A",
    "Obj_TreeConiferousDead_A",
    "Obj_TreeBurned_A",
    "Obj_TreeBurned_B-00",
    "Obj_TreeBurned_B-01",
    "Obj_TreeBroadleafLow_A",
    "Obj_TreeBroadleafLow_B",
    "FldObj_AncientStoneTower_A",
    "FldObj_RockLayerMossTreeBroadleaf_A",
};

// NON_MATCHING: register allocation and instruction scheduling differ, and the second instance is
// addressed without the bounds check the original's buffer access emits; the same operations are
// performed in the same order.
void ForestRenderer::init(sead::Heap* heap, gsys::ModelScene* scene) {
    mWorkHeap = sead::ExpHeap::create(0xc0000, "ForestRenderer - WorkHeap", heap, 8,
                                      sead::Heap::cHeapDirection_Forward, false);

    mResHandles.tryAllocBuffer(25, heap, 8);
    for (s32 i = 0; i < 25; ++i) {
        ModelResHandle& handle = mResHandles[i];
        handle.mType = i;
        handle.mName = sModelNames[i];
        handle.mState = 1;
    }

    mDrawObjMgr.initialize(heap, scene);

    mInstanceArray.initialize(2, heap, 8);
    mInstanceArray.mInstances[0].initialize(9, true, heap, mWorkHeap, scene);
    mInstanceArray.mInstances[1].initialize(9, false, heap, mWorkHeap, scene);

    mItemArray.mItems = new (heap, 8, std::nothrow) Item[32];
    if (mItemArray.mItems)
        mItemArray.mCount = 32;

    const s32 num_items = mItemArray.mCount;
    for (s32 i = 0; i < num_items; ++i) {
        Item& item = mItemArray.mItems[i];
        item.mState = 1;
        item.mScene = scene;
        item.mArray.allocBuffer(0x800, heap, 4);
    }

    mModelPair.initialize(heap, scene);

    mState = 1;
}

// NON_MATCHING: the same operations in the same order; the packed attribute's 16-bit value is
// initialised with an unaligned halfword store instead of two byte stores.
void ForestRenderer::InstanceArray::initialize(s32 count, sead::Heap* heap, s32 alignment) {
    if (count < 1)
        return;

    Instance* instances = new (heap, alignment, std::nothrow) Instance[count];
    if (!instances)
        return;

    mCount = count;
    mInstances = instances;
}

void ForestRenderer::TaskFlags::invoked1(ksys::TaskPostRunResult* result,
                                         const ksys::TaskPostRunContext& ctx) {
    mCancelled &= ~1u;
}

// NON_MATCHING: the compiler orders the independent flag loads and the materialisation of the
// boolean result differently; the same conditions are checked in the same order.
bool ForestRenderer::stopped(bool is_stopping) {
    if (mState < 5)
        return true;

    if (mNumVertices == 0)
        return true;

    if (!StageInfo::sIsFinalTrial && !StageInfo::sIsNotDebugStageAndNotDungeon)
        return true;

    if (mState != 6)
        return false;

    if (!(mFlags & 1))
        return false;

    return mStopCount > 3;
}

// NON_MATCHING: register allocation and instruction scheduling differ, and the unchecked resource
// accessor is called directly instead of through the original's forwarder; the behaviour is the
// same.
bool ForestRenderer::ModelResHandle::loadModel() {
    if (mState == 3)
        return true;

    mState = 2;

    res::LoadRequest request;
    request.mRequester = "gfx::ForestRenderer";
    request.mIsOnDemandLoad = true;

    if (sSuppressForestRenderer && !sAllowForestModelLoad) {
        mState = 5;
        return false;
    }

    sead::FormatFixedSafeString<256> path("Model/%s.bfres", mName);
    if (!mHandle.load(path, &request) && !mHandle.load(path, &request)) {
        mState = 5;
        return false;
    }

    if ((mType == 0x15 || mType == 0x16) && !mEffectModel) {
        if (eft::System* system = eft::System::instance()) {
            auto* layout = reinterpret_cast<eft::VfxSystemLayout*>(
                gsys::ParticleMgr::instance()->getNnVfxSystem());
            mEffectModel = system->getEffectModelMgr().entry(
                layout->mEffectModelHeap, nullptr,
                static_cast<res::ModelResource*>(mHandle.getResourceUnchecked()), mName);
        }
    }

    mState = 3;
    return true;
}

// NON_MATCHING: register allocation, instruction scheduling and the placement of the stack frame
// differ; the sequence of operations is the same.
void ForestRenderer::releaseResource(bool immediate) {
    while (mTaskFlags.mCancelled & 1)
        sead::Thread::sleep(sead::TickSpan::makeFromMilliSeconds(1));

    mModelPair.mModels[0].mTextures.finalize();
    if (mModelPair.mModels[0].mModel)
        mModelPair.mModels[0].mModel->clear();
    mModelPair.mModels[0].mBound = 1;

    mModelPair.mModels[1].mTextures.finalize();
    if (mModelPair.mModels[1].mModel)
        mModelPair.mModels[1].mModel->clear();
    mModelPair.mModels[1].mBound = 1;

    for (s32 i = 0; i < mItemArray.mCount; ++i) {
        Item& item = mItemArray.mItems[i];
        item.mState = 4;
        delete item.mUnit;
        item.mUnit = nullptr;
        item.mViewIndex = -1;
        item.mTreeIndex = -1;
        item.mModelName = nullptr;
        item.mTree = 0;
        item.mNumDrawUnits = 0;
        item.mVisible = 0;
        item.mState = 1;
    }

    for (s32 i = 0; i < mInstanceArray.mCount; ++i) {
        Instance& instance = mInstanceArray.mInstances[i];
        for (s32 j = 0; j < instance.mNumUnits; ++j)
            instance.mUnits[j].release(instance.mVertices, mDrawObjMgr, true);

        for (s32 k = 0; k < 9; ++k) {
            instance.mAttribs[k].mValue = 0xffff;
            instance.mAttribs[k].mFlags = 0xff;
        }
    }

    for (s32 i = 0; i < mResHandles.size(); ++i) {
        ModelResHandle& handle = mResHandles[i];
        if (handle.mState == 1)
            continue;

        handle.mState = 4;
        if (handle.mEffectModel) {
            if (eft::System* system = eft::System::instance()) {
                system->getEffectModelMgr().requestDeleteModel(nullptr, handle.mEffectModel);
                system->getEffectModelMgr().release(nullptr, handle.mEffectModel);
                handle.mEffectModel = nullptr;
            }
        }

        if (immediate)
            handle.mHandle.resetUnitDeferredUnloadIfSuccess();
        handle.mHandle.requestUnload2();
        handle.mState = 1;
    }

    mState = 6;
}

// NON_MATCHING: register allocation and the layout of the stack frame differ; the same checks and
// buffer swap are performed in the same order.
void ForestRenderer::requestDraw() {
    if (tera::Terrain* terrain = tera::Terrain::instance()) {
        if (tera::Tera* tera = terrain->getTera()) {
            if (tera->getFlags() & 0x20)
                return;
        }
    }

    if (!StageInfo::sIsFinalTrial && !StageInfo::sIsNotDebugStageAndNotDungeon)
        return;

    if (mState < 5)
        return;

    if (mNumVertices == 0)
        return;

    if (mState == 6 && (mFlags & 1) && mStopCount > 3)
        return;

    mFlags |= 8;

    if (mState == 0x10 || mState == 0xa) {
        mModelPair.mCount = 1 - mModelPair.mCount;

        const s32 num_items = mItemArray.mCount;
        for (s32 i = 0; i < num_items; ++i) {
            Item& item = mItemArray.mItems[i];
            if (item.mState != 3)
                continue;

            gsys::ModelUnitDrawArray* draw_array = item.mUnit->getDrawArray();
            draw_array->mDrawData = item.mArray.data() + (item.mBufferIndex << 10);
            draw_array->mNumDrawUnits = item.mNumDrawUnits;
            draw_array->setSize(item.mNumDrawUnits);

            item.mSubmittedNumDrawUnits = item.mNumDrawUnits;
            item.mNumDrawUnits = 0;
            item.mBufferIndex = 1 - item.mBufferIndex;
        }

        ++mState;
    }

    if ((mFlags & (1 << 10)) || (mFlags & 1) || sSuppressForestDraw)
        return;

    const s32 index = 1 - mModelPair.mCount;
    const s32 clamped = u32(index) < 2 ? index : 0;
    ModelBinding& binding = mModelPair.mModels[clamped];
    if (binding.mBound == 2)
        binding.mModel->requestDraw();
}

// NON_MATCHING: register allocation, branch selection and the unrolling of the instance/unit loops
// differ; the same operations are performed in the same order. The graphics model manager that owns
// the heap used here is not decompiled yet, so the heap is read through a global pointer.
bool ForestRenderer::invoked2(void* arg) {
    const s32 index = mModelPair.mCount;
    const s32 clamped = u32(index) < 2 ? index : 0;
    ModelBinding& binding = mModelPair.mModels[clamped];

    binding.mTextures.finalize();
    if (binding.mModel)
        binding.mModel->clear();
    binding.mBound = 1;

    u64 view_mask = 0;
    for (s32 i = 0; i < mInstanceArray.mCount; ++i) {
        Instance& instance = mInstanceArray.mInstances[i];
        for (s32 j = 0; j < instance.mNumUnits; ++j) {
            Unit& unit = instance.mUnits[j];
            if (unit.mState == 3)
                view_mask |= unit.mVertexBuffer;
        }
    }

    u32 tree_mask = 0;
    for (s32 i = 0; i < mItemArray.mCount; ++i) {
        Item& item = mItemArray.mItems[i];
        if (item.mState != 3)
            continue;
        if (!((u64{1} << item.mViewIndex) & view_mask))
            continue;

        const u32 visible = (mFlags >> 13) & 1;
        sead::Heap* heap = sModelHeap;
        if (item.mVisible != visible) {
            item.mVisible = static_cast<u8>(visible);
            item.mUnit->resetRenderViewOption(static_cast<gsys::ModelEnum::RenderViewOption>(0),
                                              -1);
            item.mUnit->resetRenderOption(static_cast<gsys::ModelEnum::RenderOption>(2));
            ksys::gfx::UkingModelRenderOptionsMgr::instance()->setUpModel(item.mUnit,
                                                                          item.mVisible ^ 1);
        }
        binding.mModel->pushBack(item.mUnit, false, heap);
        tree_mask |= 1u << item.mTreeIndex;
    }

    binding.bind(mResHandles, tree_mask);

    const u32 old_vertices = sNumVertices;
    sNumVertices = 0;
    mCS.lock();
    for (s32 i = 0; i < mItemArray.mCount; ++i) {
        Item& item = mItemArray.mItems[i];
        if (item.mState != 3)
            continue;
        for (s32 j = 0; j < mInstanceArray.mCount; ++j)
            mInstanceArray.mInstances[j].addDrawUnits(item);
    }
    mCS.unlock();
    if (sNumVertices < old_vertices)
        sNumVertices = old_vertices;

    ++mState;
    return true;
}

// NON_MATCHING: register allocation, branch selection and the unrolling of the instance/unit loops
// differ; the same operations are performed in the same order. The graphics model manager that owns
// the heap used here is not decompiled yet, so the heap is read through a global pointer.
bool ForestRenderer::invoked3(void* arg) {
    const s32 index = mModelPair.mCount;
    const s32 clamped = u32(index) < 2 ? index : 0;
    ModelBinding& binding = mModelPair.mModels[clamped];

    mPhase = 0;
    binding.mTextures.finalize();
    if (binding.mModel)
        binding.mModel->clear();
    binding.mBound = 1;

    u64 view_mask = 0;
    u32 resource_mask = 0;
    mPhase = 1;
    if (mInstanceArray.mCount != 0) {
        for (s32 i = 0; i < mInstanceArray.mCount; ++i)
            mInstanceArray.mInstances[i].updateDrawObjects(mDrawObjMgr);

        mPhase = 2;
        for (s32 i = 0; i < mInstanceArray.mCount; ++i) {
            Instance& instance = mInstanceArray.mInstances[i];

            u64 mask = 0;
            for (s32 j = 0; j < instance.mNumUnits; ++j) {
                Unit& unit = instance.mUnits[j];
                if (unit.mState == 3)
                    mask |= unit.mVertexBuffer;
            }

            sead::FormatFixedSafeString<256> str;
            for (s32 b = 0; b < 64; ++b) {
                if ((b & 7) == 0)
                    str.append(" ");
                else
                    str.append((mask & (u64{1} << (63 - b))) ? "1" : "0");
            }

            for (s32 j = 0; j < instance.mNumUnits; ++j) {
                Unit& unit = instance.mUnits[j];
                if (unit.mState == 3) {
                    view_mask |= unit.mVertexBuffer;
                    resource_mask |= unit.mNumVertices;
                }
            }
        }
    } else {
        mPhase = 2;
    }

    // Release the items that are not drawn for any of the current views.
    mPhase = 3;
    mCS.lock();
    for (s32 i = 0; i < mItemArray.mCount; ++i) {
        Item& item = mItemArray.mItems[i];
        if (item.mState > 1 && !((u64{1} << item.mViewIndex) & view_mask)) {
            item.mState = 4;
            delete item.mUnit;
            item.mUnit = nullptr;
            item.mViewIndex = -1;
            item.mTreeIndex = -1;
            item.mModelName = nullptr;
            item.mTree = 0;
            item.mNumDrawUnits = 0;
            item.mVisible = 0;
            item.mState = 1;
        }
    }
    mCS.unlock();

    // Unload the resources that are no longer used.
    mPhase = 4;
    for (s32 i = 0; i < mResHandles.size(); ++i) {
        ModelResHandle& handle = mResHandles[i];
        if (((1u << i) & resource_mask) == 0 && handle.mState != 1) {
            handle.mState = 4;
            if (handle.mEffectModel) {
                if (eft::System* system = eft::System::instance()) {
                    system->getEffectModelMgr().requestDeleteModel(nullptr, handle.mEffectModel);
                    system->getEffectModelMgr().release(nullptr, handle.mEffectModel);
                    handle.mEffectModel = nullptr;
                }
            }
            handle.mHandle.requestUnload2();
            handle.mState = 1;
        }
    }

    // Load the resources that are used and remember whether they all loaded.
    mPhase = 5;
    bool loaded = true;
    for (s32 i = 0; i < mResHandles.size(); ++i) {
        if ((1u << i) & resource_mask)
            loaded &= mResHandles[i].loadModel();
    }
    if (loaded)
        mFlags &= ~4u;
    else
        mFlags |= 4u;

    // Create the model units for the views that need them.
    mPhase = 6;
    const s32 num_views = sead::BitFlagUtil::countOnBit(static_cast<u32>(view_mask)) +
                          sead::BitFlagUtil::countOnBit(static_cast<u32>(view_mask >> 32));
    if (num_views >= 1) {
        s32 n = 0;
        while (true) {
            mCS.lock();
            ++n;
            const s32 view = sead::BitFlagUtil::findOnBitFromRight64(view_mask, n);
            if (view < 0) {
                mCS.unlock();
                break;
            }

            Item* item = nullptr;
            if (mItemArray.mCount != 0) {
                for (s32 i = 0; i < mItemArray.mCount; ++i) {
                    Item& it = mItemArray.mItems[i];
                    if (it.mState > 1 && it.mViewIndex == view) {
                        item = &it;
                        break;
                    }
                }
                if (!item) {
                    for (s32 i = 0; i < mItemArray.mCount; ++i) {
                        Item& it = mItemArray.mItems[i];
                        if (it.mState <= 1) {
                            item = &it;
                            break;
                        }
                    }
                }
            }

            if (!item) {
                mCS.unlock();
                break;
            }

            if (item->mState < 2 || item->mState == 5)
                item->createModelUnit(view, mResHandles);

            mCS.unlock();
            if (n >= num_views)
                break;
        }
    }

    // Push the model units of the drawn items into the model.
    mPhase = 7;
    u32 tree_mask = 0;
    for (s32 i = 0; i < mItemArray.mCount; ++i) {
        Item& item = mItemArray.mItems[i];
        if (item.mState != 3)
            continue;
        if (!((u64{1} << item.mViewIndex) & view_mask))
            continue;

        const u32 visible = (mFlags >> 13) & 1;
        sead::Heap* heap = sModelHeap;
        if (item.mVisible != visible) {
            item.mVisible = static_cast<u8>(visible);
            item.mUnit->resetRenderViewOption(static_cast<gsys::ModelEnum::RenderViewOption>(0),
                                              -1);
            item.mUnit->resetRenderOption(static_cast<gsys::ModelEnum::RenderOption>(2));
            ksys::gfx::UkingModelRenderOptionsMgr::instance()->setUpModel(item.mUnit,
                                                                          item.mVisible ^ 1);
        }
        binding.mModel->pushBack(item.mUnit, false, heap);
        tree_mask |= 1u << item.mTreeIndex;
    }
    binding.bind(mResHandles, tree_mask);

    mPhase = 8;
    const u32 old_vertices = sNumVertices;
    sNumVertices = 0;
    mCS.lock();
    for (s32 i = 0; i < mItemArray.mCount; ++i) {
        Item& item = mItemArray.mItems[i];
        if (item.mState != 3)
            continue;
        for (s32 j = 0; j < mInstanceArray.mCount; ++j)
            mInstanceArray.mInstances[j].addDrawUnits(item);
    }
    mCS.unlock();
    if (sNumVertices < old_vertices)
        sNumVertices = old_vertices;

    mPhase = 9;
    ++mState;
    mPhase = 0;
    return false;
}

ForestRenderer::ForestRenderer()
    : mPostRunCallback{&mTaskFlags, &TaskFlags::invoked1},
      mRunCallback{this, &ForestRenderer::invoked2},
      mRunCallback2{this, &ForestRenderer::invoked3} {}

// NON_MATCHING: the original and this build order a few independent stores differently and this
// build merges two adjacent zero stores into one; the sequence of operations is the same.
ForestRenderer::~ForestRenderer() {
    releaseResource(false);

    mModelPair.release();
    mItemArray.release();

    // Release the instances before freeing the array they are stored in.
    for (s32 i = 0; i < mInstanceArray.mCount; ++i)
        mInstanceArray.mInstances[i].release();
    delete[] mInstanceArray.mInstances;
    mInstanceArray.mInstances = nullptr;
    mInstanceArray.mCount = 0;

    mDrawObjMgr.release();

    mResHandles.freeBuffer();

    if (mWorkHeap) {
        mWorkHeap->destroy();
        mWorkHeap = nullptr;
    }
}

void ForestRenderer::Instance::release() {
    mVertices.freeBuffer();

    mHeap = nullptr;

    for (s32 i = 0; i < mNumUnits; ++i)
        mUnits[i].release();
    delete[] mUnits;
    mUnits = nullptr;
    mNumUnits = 0;

    if (mDrawUnitData) {
        delete[] static_cast<u8*>(mDrawUnitData);
        mDrawUnitData = nullptr;
        mNumDrawUnits = 0;
    }
}

void ForestRenderer::Unit::release() {
    if (mState) {
        mDrawUnits.freeBuffer();
        mStateFlags = 0;
        mNumVertices = 0;
        mVertexBuffer = 0;
        mModelResource = 0;
        mVertexIndex = 0;
        mCalcViewOption = 0xff;
        mRenderOption = 0xff;
        mRenderViewOption = 0xff;
        mVertexRange = 0;
        mState = 0;
    }
}

ForestRenderer::ModelBinding::~ModelBinding() {
    release();
}

ForestRenderer::ModelPair::~ModelPair() {
    release();
}

ForestRenderer::ModelDrawObjMgr::~ModelDrawObjMgr() {
    release();
}

ForestRenderer::Item::~Item() {
    delete mUnit;
    mUnit = nullptr;
    mViewIndex = -1;
    mTreeIndex = -1;
    mModelName = nullptr;
    mTree = 0;
    mArray.freeBuffer();
}

ForestRenderer::ItemArray::~ItemArray() {
    release();
}

ForestRenderer::ModelResHandle::~ModelResHandle() {
    mHandle.unloadAndResetUnitDeferredUnload();
}

ForestRenderer::Instance::~Instance() {
    release();
}

ForestRenderer::Unit::~Unit() {
    release();
}

}  // namespace ksys::gfx
