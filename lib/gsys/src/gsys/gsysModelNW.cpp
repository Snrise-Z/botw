#include "gsys/gsysModelNW.h"

#include <g3d/aglMaterialObj.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
#include <nn/g3d/SkeletonObj.h>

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
        init_data->mPassPriority = unit->getPassPriority();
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
        unit->setPassPriority(init_data.mPassPriority);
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

int ModelNW::getBoneParentIndex(int bone_idx) const {
    return getSkeletonObj()->GetRes()->GetBone(bone_idx)->GetParentIndex();
}

void ModelNW::clearTexture(int material_idx) {
    agl::g3d::MaterialObj::ClearTexture(getModelObj()->GetMaterialObj(material_idx));
}

// NON_MATCHING: the argument registers are allocated in a different order and the mask and bits
// are computed before the shape loop instead of after it; the mask, bits and stores are identical.
void ModelNW::setMaterialShaderAssignVariation(int material_idx,
                                               ModelEnum::ShaderAssignType assign_type, int value) {
    const int shape_num = getShapeNum();
    if (shape_num < 1)
        return;

    const u32 shift = (static_cast<u32>(assign_type) & 7) * 2;
    const u32 clear_mask = ~(0x3u << shift);
    const u32 bits = static_cast<u32>(value) << shift;
    const u32 word = static_cast<u32>(assign_type) >> 3;
    for (int i = 0; i < shape_num; ++i) {
        ModelRenderUnitNW* unit = mRenderUnits[i];
        if (unit->mMaterialIndex == material_idx)
            unit->mSubMeshPriorities[word] = (unit->mSubMeshPriorities[word] & clear_mask) | bits;
    }
}

void ModelNW::enableReverseCulling(int material_idx, bool enable) {
    const int shape_num = getShapeNum();
    if (shape_num < 1)
        return;

    if (enable) {
        for (int i = 0; i < shape_num; ++i) {
            ModelRenderUnitNW* unit = mRenderUnits[i];
            if (unit->mMaterialIndex == material_idx)
                unit->setPolygonCtrl(unit->mPolygonCtrl | 0x8);
        }
    } else {
        for (int i = 0; i < shape_num; ++i) {
            ModelRenderUnitNW* unit = mRenderUnits[i];
            if (unit->mMaterialIndex == material_idx)
                unit->setPolygonCtrl(unit->mPolygonCtrl & ~0x8);
        }
    }
}

// NON_MATCHING: the not-found return is merged with the bit-test return through a shared branch;
// the bit that is returned is identical.
bool ModelNW::isReverseCullingEnabled(int material_idx) const {
    const int shape_num = getShapeNum();
    if (shape_num < 1)
        return false;

    for (int i = 0; i < shape_num; ++i) {
        const ModelRenderUnitNW* unit = mRenderUnits[i];
        if (unit->mMaterialIndex == material_idx)
            return (unit->mPolygonCtrl >> 3) & 1;
    }

    return false;
}

void ModelNW::setLodLevelNum(int lod_level_num) {
    mNumLods = static_cast<u8>(lod_level_num);
    mLodLevelNum = static_cast<u8>((mLodLevelNum & 0xe3) | (lod_level_num << 2));

    const int shape_num = getShapeNum();
    for (int i = 0; i < shape_num; ++i)
        mRenderUnits[i]->mBufferNum = static_cast<u8>(lod_level_num);
}

void ModelNW::safeGetBoneWorldMatrix(sead::Matrix34f* matrix, int bone_idx) const {
    getBoneWorldMatrix(matrix, bone_idx);
}

sead::Matrix34f* ModelNW::getBoneWorldMatrixPtr(int bone_idx) const {
    mFlags |= 4;
    return reinterpret_cast<sead::Matrix34f*>(&mBoneWorldMtxArray[bone_idx]);
}

// NON_MATCHING: the shared early-return block is laid out before the tail call instead of at the
// end of the function; the condition is identical.
void ModelNW::calcBounding() {
    if ((mFlags & 2) != 0 && mUnitBoundPtr != &mUnitBound)
        calcBounding_();
}

}  // namespace gsys
