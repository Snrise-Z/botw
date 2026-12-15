#include "gsys/gsysModelRenderUnitNW.h"

#include <heap/seadHeap.h>

#include <nn/g3d/MaterialObj.h>
#include <nn/g3d/g3d_ModelObj.h>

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

nn::g3d::MaterialObj* ModelRenderUnitNW::getMatObj() const {
    return static_cast<const ModelNW*>(mModelUnit)->mModelObj.m_Materials + mMaterialIndex;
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

}  // namespace gsys
