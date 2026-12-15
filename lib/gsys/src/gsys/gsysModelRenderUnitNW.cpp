#include "gsys/gsysModelRenderUnitNW.h"

#include <heap/seadHeap.h>
#include <math/seadBoundBox.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadSphere.h>
#include <math/seadVector.h>

#include <nn/g3d/CullingContext.h>
#include <nn/g3d/ResMaterialData.h>
#include <nn/g3d/ResMesh.h>
#include <nn/g3d/ResShape.h>
#include <nn/g3d/SubMeshRange.h>
#include <nn/g3d/g3d_ModelObj.h>

#include "gsys/gsysG3dResMaterialEx.h"
#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysModelAssignRenderInfo.h"
#include "gsys/gsysModelNW.h"

namespace gsys {

namespace {

/// Placeholder render info that a render unit's display list slots point to until the shape's
/// display lists are created. Assigned by `ModelRenderUnitNW::initialize`.
ModelAssignRenderInfo sDefaultAssignRenderInfo;

const int cPriorityHints[] = {0, 6, 5, 7, 2, 3, 4, 1};

}  // namespace

// NON_MATCHING: the member initialization stores are scheduled in a different order.
ModelRenderUnitNW::ModelRenderUnitNW() {
    mShapeRenderState = 0;
    mPolygonCtrl = 0;
    mRenderFlags = 0;
    mShapeData = nullptr;
    mMaterialData = nullptr;
    mStateFlags = 0;
    mBufferNum = 1;
    mDisplayListDirtyMask = 0;
    mFlags = 0;
    mSubMeshInfo = nullptr;
    mSubMeshPriorities[0] = 0;
    mSubMeshPriorities[1] = 0;
    mLocalLightMapIndex = -1;
}

ModelRenderUnitNW::~ModelRenderUnitNW() {
    if (mFlags & 1) {
        if (!(mFlags & 2))
            mShapeData->destroyShapeDL(&mDisplayLists);
        mFlags &= ~1;
    }

    if (mSubMeshInfo) {
        if (mShapeIndex == 0) {
            for (int i = 0; i < mModelUnit->getViewNum(); ++i) {
                if (mSubMeshInfo[i].mSubMeshRanges)
                    delete mSubMeshInfo[i].mSubMeshRanges;
                mSubMeshInfo[i].mSubMeshRanges = nullptr;
            }
        }
        delete mSubMeshInfo;
        mSubMeshInfo = nullptr;
    }
}

// NON_MATCHING: the display-list fill loop is unrolled and the pass priority half-word store is
// widened to a full-word store.
bool ModelRenderUnitNW::initialize(const ModelUnit* unit, int unit_idx, sead::Heap* heap) {
    if (!ModelRenderUnit::initialize(unit, unit_idx, heap))
        return false;

    const auto* model = static_cast<const ModelNW*>(mModelUnit);

    nn::g3d::ShapeObj* shape_obj = model->mModelObj.GetShapeObj(mShapeIndex);
    nn::g3d::ResShape* res_shape = shape_obj->mResShape;
    mMaterialIndex = res_shape->mMaterialIndex;
    mShapeData = res_shape->mEx;

    const nn::g3d::ResMaterialData* res_material =
        reinterpret_cast<const nn::g3d::ResMaterialData*>(
            model->mModelObj.GetMaterialObj(mMaterialIndex)->mResMaterial);
    mMaterialData = static_cast<G3dResMaterialEx*>(res_material->mEx);

    if (shape_obj->mSplitBlockBuffer)
        mShapeRenderState |= 2;
    else
        mShapeRenderState &= static_cast<u8>(~2);

    mPassPriority = mShapeData->mKey;

    mDisplayLists.fill(&sDefaultAssignRenderInfo);

    for (int i = 0; i < 15; ++i) {
        const int word = i >> 3;
        mSubMeshPriorities[word] &= ~(3u << ((i & 7) * 2));
    }

    return true;
}

nn::g3d::ShapeObj* ModelRenderUnitNW::getShpObj() const {
    return static_cast<const ModelNW*>(mModelUnit)->mModelObj.GetShapeObj(mShapeIndex);
}

nn::g3d::MaterialObj* ModelRenderUnitNW::getMatObj() const {
    return static_cast<const ModelNW*>(mModelUnit)->mModelObj.GetMaterialObj(mMaterialIndex);
}

int ModelRenderUnitNW::getType() const {
    return 0;
}

sead::SafeString ModelRenderUnitNW::getName() const {
    return mShapeData->getName();
}

// NON_MATCHING: the visible flag test uses different registers and schedules the loads differently.
bool ModelRenderUnitNW::isVisible() const {
    const auto* model = static_cast<const ModelNW*>(mModelUnit);
    const nn::g3d::ResShape* res_shape = getShpObj()->mResShape;

    const u16 material_index = res_shape->mMaterialIndex;
    if (!(model->mModelObj.mMaterialVisibility[material_index >> 5] &
          (1u << (material_index & 0x1f))))
        return false;

    const u16 shape_index = res_shape->mShapeIndex;
    return (model->mModelObj.mShapeVisibility[shape_index >> 5] & (1u << (shape_index & 0x1f))) !=
           0;
}

int ModelRenderUnitNW::getMeshNum() const {
    return getShpObj()->mResShape->mMeshCount;
}

int ModelRenderUnitNW::getSubMeshNum(int mesh_index) const {
    return getShpObj()->mResShape->mMeshes[mesh_index].mSubMeshCount;
}

// NON_MATCHING: the copy of the bound sphere's fields is scheduled in a different order.
void ModelRenderUnitNW::getBoundSphereImpl(sead::Sphere<sead::Vector3f>* sphere) const {
    const nn::g3d::ShapeBoundSphere* bound = getShpObj()->mBoundSphere;
    sphere->mCenter.x = bound->mCenter.x;
    sphere->mCenter.y = bound->mCenter.y;
    sphere->mCenter.z = bound->mCenter.z;
    sphere->mRadius = bound->mRadius;
}

// NON_MATCHING: the min/max pairs are computed with scalar loads instead of vector loads and the
// sub mesh index is folded into a single offset.
bool ModelRenderUnitNW::getSubMeshBoundAABB(int mesh_index, int sub_mesh_index,
                                            sead::BoundBox3<float>* aabb) const {
    const nn::g3d::ShapeObj* shape_obj = getShpObj();
    const nn::g3d::ResMesh* meshes = shape_obj->mResShape->mMeshes;

    int index = 0;
    for (int i = 0; i < mesh_index; ++i)
        index += meshes[i].mSubMeshCount;
    index += sub_mesh_index;

    const nn::g3d::SubMeshBoundAabb* bound = &shape_obj->mBoundAabbs[index];

    aabb->mMin.x = sead::Mathf::min(bound->mMin.x, bound->mMax.x);
    aabb->mMin.y = sead::Mathf::min(bound->mMin.y, bound->mMax.y);
    aabb->mMin.z = sead::Mathf::min(bound->mMin.z, bound->mMax.z);
    aabb->mMax.x = sead::Mathf::max(bound->mMin.x, bound->mMax.x);
    aabb->mMax.y = sead::Mathf::max(bound->mMin.y, bound->mMax.y);
    aabb->mMax.z = sead::Mathf::max(bound->mMin.z, bound->mMax.z);

    return true;
}

u32 ModelRenderUnitNW::getPassTextureBit() const {
    return mPassTextureBit;
}

void ModelRenderUnitNW::setPolygonCtrl(u32 polygon_ctrl) {
    mPolygonCtrl = static_cast<u8>(polygon_ctrl);
}

void ModelRenderUnitNW::setDisplayListDirty() {
    const auto* model = static_cast<const ModelNW*>(mModelUnit);
    mDisplayListDirtyMask = static_cast<u8>((1 << model->mBufferNum) + 0xff);
}

int ModelRenderUnitNW::getPriorityHintFromType(ModelEnum::PriorityHintType type, bool negative) {
    const int hint = cPriorityHints[static_cast<u32>(type)];
    return negative ? -hint : hint;
}

// NON_MATCHING: the entry initialization loop is unrolled differently.
void ModelRenderUnitNW::createSubMeshInfo(sead::Heap* heap) {
    const int view_num = mModelUnit->getViewNum();
    SubMeshInfo* info = new (heap, 8) SubMeshInfo[view_num];
    mSubMeshInfo = info;

    for (int i = 0; i < view_num; ++i) {
        info[i].mSubMeshRanges = nullptr;
        info[i].mSubMeshRange = nullptr;
        info[i].mLod = 0xff;
    }
}

// NON_MATCHING: the range pointer uses a different register and the terminating stores are
// scheduled differently.
bool ModelRenderUnitNW::calcViewFrustumCulling(int view_index, int mesh_index, int lod,
                                               const agl::cull::ViewFrustumCulling& culling,
                                               const nn::g3d::ViewVolume& view_volume, float* out) {
    if (!isInsideViewFrustum(culling, out))
        return false;

    if (!mSubMeshInfo)
        return true;

    if (!(mShapeRenderState & 1)) {
        if (getSubMeshNum(lod) < 2) {
            mSubMeshInfo[0].mLod = 0xff;
            return true;
        }
    }

    nn::g3d::CullingContext context;
    nn::g3d::SubMeshRange* range = mSubMeshInfo[view_index].mSubMeshRanges;

    while (getShpObj()->TestSubMeshIntersection(&context, view_volume, lod)) {
        range->mSubMeshIndex = static_cast<u16>(context.mSubMeshIndex);
        range->mSubMeshCount = static_cast<u16>(context.mSubMeshCount);
        range->mLod = static_cast<u16>(lod);
        ++range;
    }

    range->mSubMeshIndex = 0;
    range->mSubMeshCount = 0;
    range->mLod = 0;

    mSubMeshInfo[view_index].mLod = static_cast<u8>(lod);
    return mSubMeshInfo[view_index].mSubMeshRanges[0].mSubMeshCount != 0;
}

}  // namespace gsys
