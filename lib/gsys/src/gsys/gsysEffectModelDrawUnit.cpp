#include "gsys/gsysEffectModelDrawUnit.h"

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include <gsys/gsysEffectModelDrawMgr.h>
#include <gsys/gsysMemBuffer.h>
#include <gsys/gsysModel.h>
#include <gsys/gsysModelDrawObj.h>
#include <gsys/gsysModelResource.h>
#include <gsys/gsysModelScene.h>
#include <gsys/gsysModelUnit.h>
#include <gsys/gsysModelUnitDrawArray.h>

namespace gsys {

// NON_MATCHING: the compiler keeps base registers for the per-unit arrays and reloads the members
// from `this` at a few points where the original reused a held address, so the stack frame size and
// the exact instruction sequence differ; the allocations, the loop bounds and the layout written
// are identical.
bool EffectModelDrawUnit::initialize(const CreateArg& arg, sead::Heap* heap) {
    const s32 model_size_before = heap->getFreeSize();
    createModel(arg, heap);
    const s32 model_size_after = heap->getFreeSize();

    mRefStride = arg.mCreateFlags;
    mNumViews = mModel->getUnits().size();
    const s32 num_instances = mRefStride * mNumViews;

    const s32 count_buffer_size = (mNumViews * 2 + 7) & ~7;
    const s32 unit_buffer_size = mNumViews * 8;
    const s32 draw_obj_buffer_size = num_instances * 8;
    const s32 instance_buffer_size = (num_instances * 2 + 7) & ~7;
    const s32 buffer_size =
        count_buffer_size + unit_buffer_size + draw_obj_buffer_size + instance_buffer_size;

    MemBuffer buffer;
    mBuffer = buffer.tryAlloc(heap, buffer_size, 8);
    if (!mBuffer)
        return false;

    if (mNumViews > 0)
        mViewInstanceCounts = static_cast<s16*>(buffer.alloc(mNumViews * sizeof(s16), 8));
    else
        mViewInstanceCounts = nullptr;

    if (mNumViews > 0)
        mViewDrawStreams =
            static_cast<ModelUnit**>(buffer.alloc(mNumViews * sizeof(ModelUnit*), 8));
    else
        mViewDrawStreams = nullptr;

    if (num_instances > 0) {
        mViewRefs =
            static_cast<ModelDrawObj**>(buffer.alloc(num_instances * sizeof(ModelDrawObj*), 8));
        mInstanceEntries =
            static_cast<Instance*>(buffer.alloc(num_instances * sizeof(Instance), 8));
        for (u32 i = 0; i < static_cast<u32>(num_instances); ++i)
            mViewRefs[i] = nullptr;
    } else {
        mViewRefs = nullptr;
        mInstanceEntries = nullptr;
    }

    mNumInstances = 0;
    for (u32 i = 0; i < mNumViews; ++i) {
        ModelUnit* unit = mModel->getUnits().unsafeAt(i)->mModelUnit;
        unit->getDrawArray()->mDrawData = mViewRefs + mRefStride * i;
        unit->getDrawArray()->mNumDrawUnits = mRefStride;
        mViewInstanceCounts[i] = 0;
        mViewDrawStreams[i] = unit;
    }

    const s32 buffer_size_after = heap->getFreeSize();
    mModelMemorySize = model_size_before - model_size_after;
    mBufferMemorySize = model_size_after - buffer_size_after;
    return true;
}

bool EffectModelDrawUnit::createModel(const CreateArg& arg, sead::Heap* heap) {
    Model::CreateArg model_arg;
    model_arg.mNumViews = arg.mNumViews;

    Model* model;
    if (arg.mModelNames != nullptr && arg.mNumModels != 0) {
        model = Model::create(arg.mModelResource, arg.mModelNames, arg.mNumModels,
                              "EffectModelDrawUnit", model_arg, heap, nullptr);
    } else {
        model = Model::create(arg.mModelResource, "EffectModelDrawUnit", model_arg, heap, nullptr);
    }

    mModel = model;
    mModel->bind(arg.mScene);

    for (s32 i = 0; i < mModel->getUnits().size(); ++i) {
        ModelUnit* unit = mModel->getUnits().unsafeAt(i)->mModelUnit;
        ModelUnitDrawArray::CreateArg draw_arg;
        draw_arg.mNumDrawUnits = 0;
        draw_arg.mCreateDrawObjs = false;
        draw_arg.mCreateLocalLightMap = false;
        unit->createDrawArray(draw_arg, heap);
    }

    return true;
}

// NON_MATCHING: the compiler schedules the matrix/scale stores differently, folds the two bitfield
// writes into one insert (`bfxil` instead of `orr`) and stores the dirty flag once instead of the
// original's redundant duplicate store; the values written are identical.
bool EffectModelDrawUnit::addInstance(EffectModelDrawMgr* mgr, u32 view,
                                      const sead::Matrix34f& matrix, const sead::Vector3f& position,
                                      const agl::lght::LocalLightMapObj* light,
                                      u16 instance_value) {
    const u32 clamped_view = view < mNumViews ? view : 0;
    if (mViewInstanceCounts[clamped_view] >= mRefStride)
        return false;

    mgr->mMutex.lock();
    s16 draw_obj_index;
    if (mgr->mFlags < mgr->mNumDrawObjs)
        draw_obj_index = mgr->mFlags++;
    else
        draw_obj_index = -1;
    mgr->mMutex.unlock();

    mgr->mMutex.lock();
    ModelDrawObj* draw_obj = nullptr;
    if (draw_obj_index >= 0 && draw_obj_index < mgr->mNumDrawObjs)
        draw_obj = &mgr->mDrawObjs[draw_obj_index];
    mgr->mMutex.unlock();

    if (draw_obj != nullptr) {
        draw_obj->mMatrix = matrix;
        draw_obj->mFlags |= 2;
        draw_obj->mScale = position;
        draw_obj->setReferenceLocalLightMapObj(light);
        draw_obj->mShapeIndex = instance_value;

        ++mViewInstanceCounts[clamped_view];
        const u32 index = mNumInstances++;
        mInstanceEntries[index].mDrawObjIndex = draw_obj_index;
        mInstanceEntries[index].mViewIndex = clamped_view;
    }

    return true;
}

void EffectModelDrawUnit::pushBack(EffectModelDrawMgr* mgr) {
    for (u32 i = 0; i < mNumViews; ++i)
        mModel->getUnits().unsafeAt(i)->mModelUnit->getDrawArray()->mSize = 0;

    if (mNumInstances == 0)
        return;

    bool added = false;
    for (u32 i = 0; i < mNumInstances; ++i) {
        const Instance instance = mInstanceEntries[i];
        const s32 draw_obj_index = instance.mDrawObjIndex;
        const u32 view = instance.mViewIndex;
        ModelUnit* unit = mViewDrawStreams[view];

        mgr->mMutex.lock();
        ModelDrawObj* draw_obj = nullptr;
        if (draw_obj_index < mgr->mNumDrawObjs)
            draw_obj = &mgr->mDrawObjs[draw_obj_index];
        mgr->mMutex.unlock();

        if (draw_obj != nullptr) {
            ModelUnitDrawArray* draw_array = unit->getDrawArray();
            static_cast<ModelDrawObj**>(draw_array->mDrawData)[draw_array->mSize++] = draw_obj;
            added = true;
        }
    }

    if (added)
        mModel->requestDraw();
}

}  // namespace gsys
