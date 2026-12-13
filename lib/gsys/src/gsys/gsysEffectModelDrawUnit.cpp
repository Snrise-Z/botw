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

    mMaxInstancesPerModel = arg.mCreateFlags;
    mNumModels = mModel->getUnits().size();
    const s32 num_instances = mMaxInstancesPerModel * mNumModels;

    const s32 count_buffer_size = (mNumModels * 2 + 7) & ~7;
    const s32 unit_buffer_size = mNumModels * 8;
    const s32 draw_obj_buffer_size = num_instances * 8;
    const s32 instance_buffer_size = (num_instances * 2 + 7) & ~7;
    const s32 buffer_size =
        count_buffer_size + unit_buffer_size + draw_obj_buffer_size + instance_buffer_size;

    MemBuffer buffer;
    mBuffer = buffer.tryAlloc(heap, buffer_size, 8);
    if (!mBuffer)
        return false;

    if (mNumModels > 0)
        mInstanceCounts = static_cast<s16*>(buffer.alloc(mNumModels * sizeof(s16), 8));
    else
        mInstanceCounts = nullptr;

    if (mNumModels > 0)
        mModelUnits = static_cast<ModelUnit**>(buffer.alloc(mNumModels * sizeof(ModelUnit*), 8));
    else
        mModelUnits = nullptr;

    if (num_instances > 0) {
        mDrawObjs =
            static_cast<ModelDrawObj**>(buffer.alloc(num_instances * sizeof(ModelDrawObj*), 8));
        mInstances = static_cast<Instance*>(buffer.alloc(num_instances * sizeof(Instance), 8));
        for (u32 i = 0; i < static_cast<u32>(num_instances); ++i)
            mDrawObjs[i] = nullptr;
    } else {
        mDrawObjs = nullptr;
        mInstances = nullptr;
    }

    mNumInstances = 0;
    for (u32 i = 0; i < static_cast<u32>(mNumModels); ++i) {
        ModelUnit* unit = mModel->getUnits().unsafeAt(i)->mModelUnit;
        unit->getDrawArray()->mDrawData = mDrawObjs + mMaxInstancesPerModel * i;
        unit->getDrawArray()->mNumDrawUnits = mMaxInstancesPerModel;
        mInstanceCounts[i] = 0;
        mModelUnits[i] = unit;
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
bool EffectModelDrawUnit::addInstance(EffectModelDrawMgr* mgr, u32 model_index,
                                      const sead::Matrix34f& mtx, const sead::Vector3f& scale,
                                      const agl::lght::LocalLightMapObj* light, u16 shape_index) {
    const u32 model = model_index < static_cast<u32>(mNumModels) ? model_index : 0;
    if (mInstanceCounts[model] >= mMaxInstancesPerModel)
        return false;

    mgr->mMutex.lock();
    s16 draw_obj_index;
    if (mgr->mDrawObjIndex < mgr->mNumDrawObjs)
        draw_obj_index = mgr->mDrawObjIndex++;
    else
        draw_obj_index = -1;
    mgr->mMutex.unlock();

    mgr->mMutex.lock();
    ModelDrawObj* draw_obj = nullptr;
    if (draw_obj_index >= 0 && draw_obj_index < mgr->mNumDrawObjs)
        draw_obj = &mgr->mDrawObjs[draw_obj_index];
    mgr->mMutex.unlock();

    if (draw_obj != nullptr) {
        draw_obj->mMatrix = mtx;
        draw_obj->mFlags |= 2;
        draw_obj->mScale = scale;
        draw_obj->setReferenceLocalLightMapObj(light);
        draw_obj->mShapeIndex = shape_index;

        ++mInstanceCounts[model];
        const u32 index = mNumInstances++;
        mInstances[index].mDrawObjIndex = draw_obj_index;
        mInstances[index].mModelIndex = model;
    }

    return true;
}

void EffectModelDrawUnit::pushBack(EffectModelDrawMgr* mgr) {
    for (u32 i = 0; i < static_cast<u32>(mNumModels); ++i)
        mModel->getUnits().unsafeAt(i)->mModelUnit->getDrawArray()->mSize = 0;

    if (mNumInstances == 0)
        return;

    bool added = false;
    for (u32 i = 0; i < static_cast<u32>(mNumInstances); ++i) {
        const Instance instance = mInstances[i];
        const s32 draw_obj_index = instance.mDrawObjIndex;
        const u32 model_index = instance.mModelIndex;
        ModelUnit* unit = mModelUnits[model_index];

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
