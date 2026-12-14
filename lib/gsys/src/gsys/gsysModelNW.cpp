#include "gsys/gsysModelNW.h"

#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>

#include "gsys/gsysModelDynamicEnvInfo.h"
#include "gsys/gsysModelUnitDrawArray.h"

namespace gsys {

ModelNW::CreateArg::CreateArg() {
    mResModel = nullptr;
    mLodLevelNum = 1;
    mBufferNum = -1;
    mAutoAnimation = nullptr;
    mCreateLocalLightMap = true;
    mCreateDynamicEnvInfo = true;
}

bool ModelNW::initialize(nn::g3d::ResModel* res_model, int lod_level_num, sead::Heap* heap) {
    CreateArg arg;
    arg.mResModel = res_model;
    arg.mLodLevelNum = lod_level_num;
    return initialize(arg, heap);
}

int ModelNW::getSubMeshRangeNum(int lod, int num) {
    return lod > 1 ? num + 1 : (num + 1) / 2 + 1;
}

bool ModelNW::createLocalLightMapObj(sead::Heap* heap, bool create_draw_array) {
    if (!mDynamicEnvInfo)
        return true;
    if (mDynamicEnvInfo->getReferenceLocalLightMapObj())
        return true;

    const int material_num = getMaterialNum();
    int material_idx = 0;
    while (material_idx < material_num) {
        if (getMaterialInfo(material_idx).mFlags & 0x11)
            break;
        ++material_idx;
    }
    if (material_idx >= material_num)
        return true;

    mDynamicEnvInfo->createLocalLightMapObj(heap);

    mDisplayListDirtyMask = calcDisplayListDirtyMask();

    const int shape_num = getShapeNum();
    for (int i = 0; i < shape_num; ++i)
        mRenderUnits[i]->setDisplayListDirty();

    if (create_draw_array && mDrawArray)
        mDrawArray->createLocalLightMapObj(heap);

    return true;
}

void ModelNW::setDisplayListDirty() {
    mDisplayListDirtyMask = calcDisplayListDirtyMask();

    const int shape_num = getShapeNum();
    for (int i = 0; i < shape_num; ++i)
        mRenderUnits[i]->setDisplayListDirty();
}

void ModelNW::setDisplayListDirty(int lod) {
    mDisplayListDirtyMask = calcDisplayListDirtyMask();
    mRenderUnits[lod]->setDisplayListDirty();
}

void ModelNW::getMaterialUserData(ModelNW** model, u16* index, const void* user_data) {
    const auto* data = static_cast<const MaterialUserData*>(user_data);
    if (model)
        *model = data->mModel;
    if (index)
        *index = data->mMaterialIndex;
}

ModelUnitDrawArray* ModelNW::createDrawArray(const ModelUnitDrawArray::CreateArg& arg,
                                             sead::Heap* heap) {
    ModelUnitDrawArray* draw_array = ModelUnit::createDrawArray(arg, heap);

    for (int i = 0; i < getShapeNum(); ++i)
        mDrawArray->createModelRenderUnitNW_(i, heap);

    gatherVisibleModelRenderUnit();
    return draw_array;
}

ModelRenderUnitNW* ModelNW::createRenderUnit_(int shape_index, RenderUnitInitData* init_data,
                                              u64 size, sead::Heap* heap) {
    ModelRenderUnitNW* unit = mRenderUnits[shape_index];
    if (unit) {
        init_data->mValid = 1;
        init_data->mSubMeshRangeNum = unit->mSubMeshRangeNum;
        for (int i = 0; i < 15; ++i) {
            init_data->mSubMeshPriorities[i] =
                static_cast<u8>((unit->mSubMeshPriorities[i >> 3] >> ((i & 7) * 2)) & 0x3);
        }
        delete unit;
        mRenderUnits[shape_index] = nullptr;
    }

    if (!heap)
        heap = sead::HeapMgr::instance()->getCurrentHeap();

    return static_cast<ModelRenderUnitNW*>(heap->alloc(size, 0x20));
}

bool ModelNW::initRenderUnit_(ModelRenderUnitNW* unit, int shape_index,
                              const RenderUnitInitData& init_data, sead::Heap* heap) {
    if (!unit->initialize(this, shape_index, heap))
        return false;

    if (init_data.mValid) {
        unit->mSubMeshRangeNum = init_data.mSubMeshRangeNum;
        for (int i = 0; i < 15; ++i) {
            const int word = i >> 3;
            const int shift = (i & 7) * 2;
            const u32 value = static_cast<u32>(init_data.mSubMeshPriorities[i]) << shift;
            unit->mSubMeshPriorities[word] =
                (unit->mSubMeshPriorities[word] & ~(0x3u << shift)) | value;
        }
    }

    mRenderUnits[shape_index] = unit;
    return true;
}

}  // namespace gsys
