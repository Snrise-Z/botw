#include "gsys/gsysModelRenderUnitNW.h"

#include <heap/seadHeap.h>

#include <nn/g3d/MaterialObj.h>
#include <nn/g3d/g3d_ResMesh.h>
#include <nn/g3d/g3d_ShapeObj.h>
#include <nn/g3d/g3d_Sphere.h>
#include <nn/g3d/g3d_SubMeshRange.h>

#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysModelNW.h"

namespace gsys {

namespace {

const int cPriorityHints[] = {0, 6, 5, 7, 2, 3, 4, 1};

}  // namespace

ModelRenderUnitNW::ModelRenderUnitNW() {
    mShapeRenderState = 0;
    mPolygonCtrl = 0;
    mEnvObjSetIndex = 0;
    mShapeData = nullptr;
    mMaterialData = nullptr;
    mBufferNum = 1;
    mUserUniformBlockMask = 0;
    mDisplayListDirtyMask = 0;
    mFlags = 0;
    mSubMeshInfo = nullptr;
    mLightMapIndices = -1;
    mSubMeshPriorities[0] = 0;
    mSubMeshPriorities[1] = 0;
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

nn::g3d::ShapeObj* ModelRenderUnitNW::getShpObj() const {
    const auto* model = static_cast<const ModelNW*>(mModelUnit);
    return &model->getModelObj()->GetShapes()[mShapeIndex];
}

nn::g3d::MaterialObj* ModelRenderUnitNW::getMatObj() const {
    const nn::g3d::ModelObj* model_obj = static_cast<const ModelNW*>(mModelUnit)->getModelObj();
    return &model_obj->GetMaterials()[mMaterialIndex];
}

int ModelRenderUnitNW::getType() const {
    return 0;
}

sead::SafeString ModelRenderUnitNW::getName() const {
    return mShapeData->getName();
}

// NON_MATCHING: the bit index and visibility word calculations are scheduled in a different
// order for both tests. The material test still short-circuits the bone test.
bool ModelRenderUnitNW::isVisible() const {
    const auto* model = static_cast<const ModelNW*>(mModelUnit)->getModelObj();
    const auto* shape = getShpObj();
    return ModelNW::isVisibilityBitSet(model->mMaterialVisibilityFlags,
                                       shape->GetResShape()->mMaterialIndex) &&
           ModelNW::isVisibilityBitSet(model->mBoneVisibilityFlags,
                                       shape->GetResShape()->mBoundMtxIndex);
}

int ModelRenderUnitNW::getMeshNum() const {
    return getShpObj()->GetResShape()->mLod;
}

int ModelRenderUnitNW::getSubMeshNum(int mesh_index) const {
    return getShpObj()->GetResShape()->mResMesh[mesh_index].subMeshCount;
}

void ModelRenderUnitNW::getBoundSphereImpl(sead::Sphere<sead::Vector3f>* sphere) const {
    const auto& bound = getShpObj()->GetBoundSphereArray()[0];
    const f32 radius = bound.mRadius;
    sphere->mCenter.x = bound.mPosition.x;
    sphere->mCenter.y = bound.mPosition.y;
    sphere->mCenter.z = bound.mPosition.z;
    sphere->mRadius = radius;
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

void ModelRenderUnitNW::createSubMeshInfo(sead::Heap* heap) {
    const int view_num = mModelUnit->getViewNum();
    mSubMeshInfo = new (heap, 8) SubMeshInfo[view_num];

    for (int i = 0; i < view_num; ++i) {
        mSubMeshInfo[i].mSubMeshRanges = nullptr;
        mSubMeshInfo[i].mSubMeshRange = nullptr;
        mSubMeshInfo[i].mLod = 0xff;
    }
}

}  // namespace gsys
