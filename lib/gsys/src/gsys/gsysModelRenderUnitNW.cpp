#include "gsys/gsysModelRenderUnitNW.h"

#include <heap/seadHeap.h>

#include <nn/g3d/MaterialObj.h>
#include <nn/g3d/SubMeshRange.h>

#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysModelNW.h"
#include "nn/g3d/ModelObjView.h"

namespace gsys {

namespace {

const int cPriorityHints[] = {0, 6, 5, 7, 2, 3, 4, 1};

}  // namespace

ModelRenderUnitNW::ModelRenderUnitNW() {
    mShapeRenderState = 0;
    mPolygonCtrl = 0;
    mRenderFlags = 0;
    mShapeData = nullptr;
    mMaterialData = nullptr;
    mBufferNum = 1;
    mUserUniformBlockMask = 0;
    mDisplayListDirtyMask = 0;
    mFlags = 0;
    mSubMeshInfo = nullptr;
    mLocalLightMapIndex = -1;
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

nn::g3d::MaterialObj* ModelRenderUnitNW::getMatObj() const {
    const auto* view = reinterpret_cast<const nn::g3d::ModelObjView*>(
        static_cast<const ModelNW*>(mModelUnit)->getModelObj());
    return &view->mMaterials[mMaterialIndex];
}

int ModelRenderUnitNW::getType() const {
    return 0;
}

sead::SafeString ModelRenderUnitNW::getName() const {
    return mShapeData->getName();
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
