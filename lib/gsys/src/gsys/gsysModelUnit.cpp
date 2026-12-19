#include "gsys/gsysModelUnit.h"

#include <basis/seadNew.h>
#include <detail/aglPrivateResource.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>
#include <new>
#include <nn/g3d/g3d_ViewVolume.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "gsys/gsysMemBuffer.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelQueueResult.h"
#include "gsys/gsysModelRenderUnit.h"
#include "gsys/gsysModelRenderUnitSortNode.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelSceneGI.h"
#include "gsys/gsysModelSceneShadow.h"
#include "gsys/gsysModelUnitCallbackArg.h"
#include "gsys/gsysModelUnitDrawArray.h"
#include "gsys/gsysModelViewData.h"
#include "gsys/gsysModelViewInfo.h"
#include "gsys/gsysModelViewLodData.h"

namespace gsys {

/// Whether the draw object stream stores per-instance records instead of a list of draw object
/// pointers; the stream is only ever opened with this enabled while the draw objects are not
/// z-sorted.
__attribute__((visibility("hidden"))) bool sStoreDrawObjRecords = true;
/// Whether the draw objects that are queued into the stream are marked visible.
__attribute__((visibility("hidden"))) bool sDrawObjStreamVisible = false;

// NON_MATCHING: the member initialization is scheduled in a different order and the unit bound
// vector is materialized differently; the logic is identical.
ModelUnit::ModelUnit() : mName("モデル") {
    mFrustumCullingIndex = 0;
    mNumLods = 1;
    mVisibilityMask = 0xffff;
    mDepthShadowCascade = 0xff;
    mRenderOptionFlags = 0;
    mShapeNum = 0;
    mAttributeFlags = Attribute::BufferSwap;
    mCullResult = 0xffff;
    mNumVisibleRenderUnits = 0;
    mFrame = 0;
    mCullingId = 0;
    mQueueFlags = 0;
    mVisibleRenderUnits = nullptr;
    mDrawArray = nullptr;
    mQueueData = nullptr;
    mOcclusionQuery = nullptr;
    mUnitBound = sead::Vector4f::zero;
    mUnitBoundPtr = &mUnitBound;
    mViewMaterialInfo = nullptr;
    mViewData = nullptr;
    mMaterialInfo = nullptr;
    mUserUniformBlocks[0] = nullptr;
    mUserUniformBlocks[1] = nullptr;
    mUserUniformBlocks[2] = nullptr;
    mRenderData = nullptr;
    mCullCallback = nullptr;
}

ModelUnit::~ModelUnit() {
    if (mFlags.isOn(Flag::HasViewData) && mViewData) {
        delete mViewData;
        mViewData = nullptr;
    }

    if (mDrawArray) {
        delete mDrawArray;
        mDrawArray = nullptr;
    }
}

int ModelUnit::getBoneNum() const {
    return 1;
}

int ModelUnit::searchBoneIndex(const sead::SafeString&) const {
    return -1;
}

sead::SafeString ModelUnit::getBoneName(int) const {
    return sead::SafeString::cEmptyString;
}

void ModelUnit::setBoneLocalMatrix(const sead::Matrix34f&, const sead::Vector3f&, int) {}

void ModelUnit::setBoneLocalRTMatrix(const sead::Matrix34f&, int) {}

void ModelUnit::setBoneLocalScale(const sead::Vector3f&, int) {}

void ModelUnit::getBoneLocalMatrix(sead::Matrix34f*, sead::Vector3f*, int) const {}

void ModelUnit::setBoneWorldMatrix(const sead::Matrix34f&, int) {}

void ModelUnit::getBoneWorldMatrix(sead::Matrix34f*, int) const {}

sead::Matrix34f* ModelUnit::getBoneWorldMatrixPtr(int) const {
    return nullptr;
}

void ModelUnit::safeGetBoneWorldMatrix(sead::Matrix34f*, int) const {}

void ModelUnit::setBoneVisible(int, bool) {}

bool ModelUnit::isBoneVisible(int) const {
    return true;
}

int ModelUnit::getBoneParentIndex(int) const {
    return -1;
}

void ModelUnit::clearBoneLocalMatrix() {}

int ModelUnit::searchMaterialIndex(const sead::SafeString&) const {
    return -1;
}

sead::SafeString ModelUnit::getMaterialName(int) const {
    return sead::SafeString::cEmptyString;
}

int ModelUnit::searchMaterialParamIndex(int, const sead::SafeString&) const {
    return -1;
}

sead::SafeString ModelUnit::getMaterialParamName(int, int) const {
    return sead::SafeString::cEmptyString;
}

bool ModelUnit::getMaterialParamBool(int, int) const {
    return false;
}

void ModelUnit::setMaterialParamBool(int, int, bool) {}

int ModelUnit::getMaterialParamInt(int, int) const {
    return 0;
}

void ModelUnit::setMaterialParamInt(int, int, int) {}

u32 ModelUnit::getMaterialParamU32(int, int) const {
    return 0;
}

void ModelUnit::setMaterialParamU32(int, int, u32) {}

float ModelUnit::getMaterialParamF32(int, int) const {
    return 0.0f;
}

void ModelUnit::setMaterialParamF32(int, int, float) {}

const sead::Vector2f& ModelUnit::getMaterialParamVector2f(int, int) const {
    return sead::Vector2f::zero;
}

void ModelUnit::setMaterialParamVector2f(int, int, const sead::Vector2f&) {}

const sead::Vector3f& ModelUnit::getMaterialParamVector3f(int, int) const {
    return sead::Vector3f::zero;
}

void ModelUnit::setMaterialParamVector3f(int, int, const sead::Vector3f&) {}

const sead::Vector4f& ModelUnit::getMaterialParamVector4f(int, int) const {
    return sead::Vector4f::ones;
}

void ModelUnit::setMaterialParamVector4f(int, int, const sead::Vector4f&) {}

const sead::Color4f& ModelUnit::getMaterialParamColor4f(int, int) const {
    return sead::Color4f::cBlack;
}

void ModelUnit::setMaterialParamColor4f(int, int, const sead::Color4f&) {}

sead::Color4f ModelUnit::getMaterialParamColor3f(int, int) const {
    return sead::Color4f(0.0f, 0.0f, 0.0f, 1.0f);
}

void ModelUnit::setMaterialParamColor3f(int, int, const sead::Color4f&) {}

void ModelUnit::getMaterialParamTexSRT(int, int, sead::Vector2f*, float*, sead::Vector2f*) const {}

void ModelUnit::setMaterialParamTexSRT(int, int, const sead::Vector2f&, float,
                                       const sead::Vector2f&) {}

sead::Matrix34f* ModelUnit::getMaterialParamEffectMatrixPtr(int, int) const {
    return nullptr;
}

void ModelUnit::setMaterialParamEffectMatrixPtr(int, int, sead::Matrix34f*) {}

float ModelUnit::getMaterialParamXluAlpha(int, int) const {
    return 1.0f;
}

bool ModelUnit::setMaterialParamXluAlpha(int, int, float) {
    return false;
}

void ModelUnit::clearMaterialParameter(int) {}

void ModelUnit::clearTexture(int) {}

void ModelUnit::setMaterialShaderAssignVariation(int, ModelEnum::ShaderAssignType, int) {}

void* ModelUnit::createSubMeshRangeBuffer(sead::Heap*) const {
    return nullptr;
}

void ModelUnit::setSubMeshRangeBuffer(int, void*) {}

void ModelUnit::setSubMeshRangeBufferVisible(int, int, const bool*) {}

int ModelUnit::countPolygonNum() const {
    return 1;
}

bool ModelUnit::isDefaultRenderOptionEnabled(int, ModelEnum::RenderOption) const {
    return false;
}

bool ModelUnit::isDefaultRenderViewOptionEnabled(int, ModelEnum::RenderViewOption, int) const {
    return false;
}

void ModelUnit::setUserUniformBlock(int index, agl::UniformBlock* block) {
    mUserUniformBlocks[index] = block;
}

void ModelUnit::enableReverseCulling(int, bool) {}

bool ModelUnit::isReverseCullingEnabled(int) const {
    return false;
}

void ModelUnit::setLodLevelNum(int lod_level_num) {
    mNumLods = lod_level_num;
}

bool ModelUnit::check(BoolType) const {
    return false;
}

void ModelUnit::calcBounding() {}

void ModelUnit::bind(const ModelScene*) {}

void ModelUnit::bindResource() {}

void ModelUnit::syncResource() {}

void ModelUnit::unbindResource() {}

void ModelUnit::calcWorld(const sead::Matrix34f&, const sead::Vector3f&) {}

void ModelUnit::postCalcWorld(const ModelScene*, u32, u32, const ModelViewData*, int) {}

void ModelUnit::calcBeforeDraw(ModelScene*, const gsys::ModelViewData*, int) {}

void ModelUnit::forceCalcDrawSetup() {}

bool ModelUnit::setUpMaterialImpl(int, sead::Heap*) {
    return true;
}

ModelUnitDrawArray* ModelUnit::createDrawArray(const ModelUnitDrawArray::CreateArg& arg,
                                               sead::Heap* heap) {
    sead::Heap* debug_heap = agl::detail::PrivateResource::instance()->getDebugHeap();
    mDrawArray = new (heap, 8) ModelUnitDrawArray();
    mDrawArray->initialize_(this, arg, heap, debug_heap);
    return mDrawArray;
}

void ModelUnit::gatherVisibleModelRenderUnit() {
    mNumVisibleRenderUnits = 0;
    for (int i = 0; i < getShapeNum(); ++i) {
        if (getModelRenderUnit(i)->isVisible())
            mVisibleRenderUnits[mNumVisibleRenderUnits++] = getModelRenderUnit(i);
    }
}

void ModelUnit::setMaterialVisibleAll(bool visible) {
    const int material_num = getMaterialNum();
    for (int i = 0; i < material_num; ++i)
        setMaterialVisible(i, visible);
}

void ModelUnit::setLodParameter(float lod0, float lod1, int view_index) {
    float scale;
    if (lod0 == lod1)
        scale = 1.0f;
    else
        scale = 1.0f / (lod0 - lod1);

    if (view_index == -1) {
        for (int i = 0; i < getViewNum(); ++i) {
            mViewData[i].mLod.mLodScale = scale;
            mViewData[i].mLod.mLodDistance0 = lod0;
            mViewData[i].mLod.mLodDistance1 = lod1;
        }
    } else {
        mViewData[view_index].mLod.mLodScale = scale;
        mViewData[view_index].mLod.mLodDistance0 = lod0;
        mViewData[view_index].mLod.mLodDistance1 = lod1;
    }
}

void ModelUnit::setXluAlpha(float alpha, int material_idx, int view_index) {
    if (view_index == -1) {
        if (material_idx == -1) {
            const int material_num = getMaterialNum();
            for (int m = 0; m < material_num; ++m) {
                const int view_num = getViewNum();
                for (int v = 0; v < view_num; ++v)
                    if (setMaterialParamXluAlpha(m, v, alpha)) {
                        mFlags.set(Flag::Dirty);
                        mMaterialInfo[m].mFlags |= 2;
                    }
            }
        } else {
            const int view_num = getViewNum();
            for (int v = 0; v < view_num; ++v)
                if (setMaterialParamXluAlpha(material_idx, v, alpha)) {
                    mFlags.set(Flag::Dirty);
                    mMaterialInfo[material_idx].mFlags |= 2;
                }
        }
    } else {
        if (material_idx == -1) {
            const int material_num = getMaterialNum();
            for (int m = 0; m < material_num; ++m)
                if (setMaterialParamXluAlpha(m, view_index, alpha)) {
                    mFlags.set(Flag::Dirty);
                    mMaterialInfo[m].mFlags |= 2;
                }
        } else {
            if (setMaterialParamXluAlpha(material_idx, view_index, alpha)) {
                mFlags.set(Flag::Dirty);
                mMaterialInfo[material_idx].mFlags |= 2;
            }
        }
    }
}

// NON_MATCHING: the loop counter and status flag use different registers and the option mask
// complement is materialized differently; the logic is identical.
void ModelUnit::enableRenderViewOption(int material_idx, ModelEnum::RenderViewOption option,
                                       bool enabled, int view_index) {
    const int bit = 1 << static_cast<int>(option);
    if (view_index == -1) {
        bool changed = false;
        if (enabled) {
            for (int v = 0; v < getViewNum(); ++v) {
                ViewMaterialInfo& info = mViewMaterialInfo[material_idx * getViewNum() + v];
                int mask = info.mRenderViewOptionMask;
                if (!(mask & bit)) {
                    mask |= bit;
                    info.mRenderViewOptionMask = mask;
                    changed = true;
                }
            }
        } else {
            const int not_bit = ~bit;
            for (int v = 0; v < getViewNum(); ++v) {
                ViewMaterialInfo& info = mViewMaterialInfo[material_idx * getViewNum() + v];
                int mask = info.mRenderViewOptionMask;
                if (mask & bit) {
                    mask &= not_bit;
                    info.mRenderViewOptionMask = mask;
                    changed = true;
                }
            }
        }

        if (changed) {
            mFlags.set(Flag::Dirty);
            mMaterialInfo[material_idx].mFlags |= 2;
        }
        return;
    }

    ViewMaterialInfo& info = mViewMaterialInfo[material_idx * getViewNum() + view_index];
    const int mask = info.mRenderViewOptionMask;
    if (static_cast<bool>(mask & bit) == enabled)
        return;

    info.mRenderViewOptionMask = enabled ? (mask | bit) : (mask & ~bit);
    mFlags.set(Flag::Dirty);
    mMaterialInfo[material_idx].mFlags |= 2;
}

// NON_MATCHING: register allocation differs and the material info base pointer is kept in a
// register instead of being reloaded each iteration; the logic is identical.
bool ModelUnit::setUpMaterialAndShape(int material_idx, sead::Heap* heap) {
    for (int option = 0; option < 23; ++option) {
        MaterialInfo& info = mMaterialInfo[material_idx];
        if (isDefaultRenderOptionEnabled(material_idx,
                                         static_cast<ModelEnum::RenderOption>(option)))
            info.mRenderOptionMask |= 1 << option;
        else
            info.mRenderOptionMask &= ~(1 << option);

        mFlags.set(Flag::Dirty);
        info.mFlags |= 2;
    }

    for (int v = 0; v < getViewNum(); ++v) {
        for (int option = 0; option < 9; ++option) {
            const auto view_option = static_cast<ModelEnum::RenderViewOption>(option);
            enableRenderViewOption(material_idx, view_option,
                                   isDefaultRenderViewOptionEnabled(material_idx, view_option, v),
                                   v);
        }
    }

    if (!setUpMaterialImpl(material_idx, heap))
        return false;

    for (int i = 0; i < getShapeNum(); ++i) {
        ModelRenderUnit* unit = getModelRenderUnit(i);
        if (unit->getMaterialIndex() == material_idx) {
            if (!unit->resetShader(heap))
                return false;
        }
    }

    IModelMgrCallback* callback = ModelMgr::instance()->getCallback();
    if (callback)
        callback->onSetUpModelUnitMaterialAndShape(this, material_idx, heap);

    return true;
}

// NON_MATCHING: the buffer size arithmetic uses signed multiplications where the original uses
// unsigned ones; the computed sizes are identical.
bool ModelUnit::setUpModelUnit(sead::Heap* heap) {
    const int view_num = getViewNum();
    const int material_num = getMaterialNum();
    const int shape_num = getShapeNum();

    size_t size = sead::MathSizeT::roundUp(material_num * sizeof(MaterialInfo), 8);
    size += view_num * material_num * sizeof(ViewMaterialInfo);
    size = sead::MathSizeT::roundUp(size, 8);
    size += view_num * (shape_num * 3 * sizeof(ModelRenderUnitSortNode) + sizeof(ModelViewLodData));
    size = sead::MathSizeT::roundUp(size, 8);
    size += shape_num * sizeof(ModelRenderUnit*);
    size = sead::MathSizeT::roundUp(size, 8);

    MemBuffer buffer;
    if (!buffer.tryAlloc(heap, size, 8))
        return false;

    mFlags.set(Flag::HasViewData);
    return setUpModelUnit(&buffer, heap);
}

// NON_MATCHING: register allocation and the order of the per-view and per-material
// initialization differ; the logic is identical.
bool ModelUnit::setUpModelUnit(MemBuffer* buffer, sead::Heap* heap) {
    const int view_num = getViewNum();
    if (view_num >= 1) {
        mViewData =
            static_cast<ModelViewLodData*>(buffer->alloc(view_num * sizeof(ModelViewLodData), 8));
        for (int v = 0; v < view_num; ++v)
            new (&mViewData[v].mViewInfo) ModelViewInfo();
    } else {
        mViewData = nullptr;
    }

    for (int v = 0; v < getViewNum(); ++v) {
        ModelViewLodData& data = mViewData[v];
        data.mLod.mLodThresholds[0] = 0.25f;
        data.mLod.mLodThresholds[1] = 0.125f;
        data.mLod.mLodThresholds[2] = 0.0625f;
        data.mWorkData0 = nullptr;
        data.mWorkData1 = nullptr;
        data.mWorkFlags = 0;

        setLodParameter(0.25f, 0.0625f, -1);

        const int shape_num = getShapeNum();
        if (shape_num >= 1) {
            auto* nodes = static_cast<ModelRenderUnitSortNode*>(
                buffer->alloc(shape_num * 3 * sizeof(ModelRenderUnitSortNode), 8));
            for (int s = 0; s < shape_num; ++s) {
                new (&nodes[s * 3 + 0]) ModelRenderUnitSortNode();
                new (&nodes[s * 3 + 1]) ModelRenderUnitSortNode();
                new (&nodes[s * 3 + 2]) ModelRenderUnitSortNode();
            }
            data.mSortNodes = nodes;
        } else {
            data.mSortNodes = nullptr;
        }
    }

    const int material_num = getMaterialNum();
    if (material_num >= 1) {
        mMaterialInfo =
            static_cast<MaterialInfo*>(buffer->alloc(material_num * sizeof(MaterialInfo), 8));
        for (int m = 0; m < material_num; ++m) {
            MaterialInfo& info = mMaterialInfo[m];
            info.mRenderOptionMask = 0;
            info.mXluZPrePassID = 0;
            info.mFlags = 0;
            info.mUserQueueMask = 0;
            info.mRenderStateBit = 0;
        }
    } else {
        mMaterialInfo = nullptr;
    }

    const int view_material_num = getViewNum() * getMaterialNum();
    if (view_material_num >= 1) {
        mViewMaterialInfo = static_cast<ViewMaterialInfo*>(
            buffer->alloc(view_material_num * sizeof(ViewMaterialInfo), 8));
        for (int i = 0; i < view_material_num; ++i) {
            ViewMaterialInfo& info = mViewMaterialInfo[i];
            info.mShapeMask = 0;
            info.mRenderViewOptionMask = 0;
            info.mVisibleFlags = 0;
            info.mShapeCullingMask = 0;
        }
    } else {
        mViewMaterialInfo = nullptr;
    }

    const int shape_num = getShapeNum();
    if (shape_num >= 1) {
        mVisibleRenderUnits =
            static_cast<ModelRenderUnit**>(buffer->alloc(shape_num * sizeof(ModelRenderUnit*), 8));
    } else {
        mVisibleRenderUnits = nullptr;
    }

    for (int m = 0; m < getMaterialNum(); ++m) {
        {
            MaterialInfo& info = mMaterialInfo[m];
            info.mRenderOptionMask = 0;
            info.mXluZPrePassID = 0;
            info.mFlags = 0;
            info.mRenderStateBit = 0;
        }

        for (int v = 0; v < getViewNum(); ++v) {
            ViewMaterialInfo& info = mViewMaterialInfo[m * getViewNum() + v];
            info.mShapeMask = 0;
            info.mRenderViewOptionMask = 0;
            info.mVisibleFlags = 0;
            info.mShapeCullingMask = 0;

            setXluAlpha(1.0f, m, v);
        }

        if (!setUpMaterialAndShape(m, heap))
            return false;

        bool changed = false;
        for (int v = 0; v < getViewNum(); ++v) {
            ViewMaterialInfo& info = mViewMaterialInfo[m * getViewNum() + v];
            if (!(info.mRenderViewOptionMask & 0x10)) {
                info.mRenderViewOptionMask |= 0x10;
                changed = true;
            }
        }

        if (changed) {
            mFlags.set(Flag::Dirty);
            mMaterialInfo[m].mFlags |= 2;
        }
    }

    gatherVisibleModelRenderUnit();
    mUnitBoundPtr->w = 1.0f;
    mShapeNum = getShapeNum();
    return true;
}

void ModelUnit::setShaderAssignVariation(ModelEnum::ShaderAssignType assign_type, int value) {
    const int material_num = getMaterialNum();
    for (int i = 0; i < material_num; ++i)
        setMaterialShaderAssignVariation(i, assign_type, value);
}

void ModelUnit::copyBoneLocalMatrixTo(ModelUnit* target) const {
    const int bone_num = getBoneNum();
    for (int i = 0; i < bone_num; ++i) {
        sead::Matrix34f matrix;
        sead::Vector3f scale;
        getBoneLocalMatrix(&matrix, &scale, i);
        target->setBoneLocalMatrix(matrix, scale, i);
    }
}

void ModelUnit::copyBoneWorldMatrixTo(ModelUnit* target) const {
    const int bone_num = getBoneNum();
    for (int i = 0; i < bone_num; ++i) {
        sead::Matrix34f matrix;
        getBoneWorldMatrix(&matrix, i);
        target->setBoneWorldMatrix(matrix, i);
    }
}

void ModelUnit::setMaterialVisible(int, bool) {}

bool ModelUnit::isMaterialVisible(int) const {
    return true;
}

sead::SafeString ModelUnit::getName() const {
    return sead::SafeString::cEmptyString;
}

void ModelUnit::setDebugTag(const sead::SafeStringBase<char>& tag) {
    mName = tag;
}

int ModelUnit::getViewNum() const {
    return 1;
}

void ModelUnit::setXluZPrePassID(int id) {
    const int material_num = getMaterialNum();
    for (int i = 0; i < material_num; ++i)
        mMaterialInfo[i].mXluZPrePassID = id;
}

void ModelUnit::enableReverseCulling(bool enable) {
    const int material_num = getMaterialNum();
    for (int i = 0; i < material_num; ++i)
        enableReverseCulling(i, enable);
}

// NON_MATCHING: the bitwise complement of the flag mask is emitted as a 16-bit xor instead of a
// full-width not before the and; the computed mask is identical.
void ModelUnit::enableUserQueueFlag(int flag_index, bool enable) {
    const int material_num = getMaterialNum();
    const u32 bit = 1u << flag_index;
    for (int i = 0; i < material_num; ++i) {
        if (enable)
            mMaterialInfo[i].mUserQueueMask |= bit;
        else
            mMaterialInfo[i].mUserQueueMask &= ~bit;

        mFlags.set(Flag::Dirty);
        mMaterialInfo[i].mFlags |= 2;
    }
}

void ModelUnit::calcBoundAABB(sead::BoundBox3f* aabb, bool) const {
    const float w = mUnitBoundPtr->w;
    aabb->setMin(sead::Vector3f(mUnitBoundPtr->x - w, mUnitBoundPtr->y - w, mUnitBoundPtr->z - w));
    aabb->setMax(sead::Vector3f(w + mUnitBoundPtr->x, w + mUnitBoundPtr->y, w + mUnitBoundPtr->z));
}

void ModelUnit::enableRenderOption(ModelEnum::RenderOption option, bool enable) {
    const int material_num = getMaterialNum();
    const u32 bit = 1u << static_cast<int>(option);
    for (int i = 0; i < material_num; ++i) {
        if (enable)
            mMaterialInfo[i].mRenderOptionMask |= bit;
        else
            mMaterialInfo[i].mRenderOptionMask &= ~bit;

        mFlags.set(Flag::Dirty);
        mMaterialInfo[i].mFlags |= 2;
    }
}

// NON_MATCHING: the option mask update is emitted as an and/or pair in a different operand order
// (the original computes the OR first); the logic is identical.
void ModelUnit::resetRenderOption(ModelEnum::RenderOption option) {
    const int material_num = getMaterialNum();
    const u32 bit = 1u << static_cast<int>(option);
    for (int i = 0; i < material_num; ++i) {
        if (isDefaultRenderOptionEnabled(i, option))
            mMaterialInfo[i].mRenderOptionMask |= bit;
        else
            mMaterialInfo[i].mRenderOptionMask &= ~bit;

        mFlags.set(Flag::Dirty);
        mMaterialInfo[i].mFlags |= 2;
    }
}

void ModelUnit::enableRenderViewOption(ModelEnum::RenderViewOption option, bool enable,
                                       int view_index) {
    const int material_num = getMaterialNum();
    for (int i = 0; i < material_num; ++i)
        enableRenderViewOption(i, option, enable, view_index);
}

void ModelUnit::resetRenderViewOption(ModelEnum::RenderViewOption option, int view_index) {
    const int material_num = getMaterialNum();
    if (view_index != -1) {
        for (int i = 0; i < material_num; ++i) {
            const bool enabled = isDefaultRenderViewOptionEnabled(i, option, view_index);
            enableRenderViewOption(i, option, enabled, view_index);
        }
    } else {
        for (int i = 0; i < material_num; ++i) {
            for (int v = 0; v < getViewNum(); ++v) {
                const bool enabled = isDefaultRenderViewOptionEnabled(i, option, v);
                enableRenderViewOption(i, option, enabled, v);
            }
        }
    }
}

// NON_MATCHING: the bitwise complement of the pass mask is emitted as a 16-bit xor instead of a
// full-width not before the and; the computed mask is identical.
void ModelUnit::enableUserPass(int pass_index, bool enable) {
    const int material_num = getMaterialNum();
    const u32 bit = 1u << (pass_index + 5);
    for (int i = 0; i < material_num; ++i) {
        if (enable)
            mMaterialInfo[i].mFlags |= bit;
        else
            mMaterialInfo[i].mFlags &= ~bit;

        mFlags.set(Flag::Dirty);
        mMaterialInfo[i].mFlags |= 2;
    }
}

void ModelUnit::setRenderStateBit(int material_idx, u32 bit) {
    mMaterialInfo[material_idx].mRenderStateBit = bit;
    mFlags.set(Flag::Dirty);
    mMaterialInfo[material_idx].mFlags |= 2;

    for (int i = 0; i < getShapeNum(); ++i) {
        if (getModelRenderUnit(i)->getMaterialIndex() == material_idx)
            getModelRenderUnit(i)->setRenderStateBit(bit);
    }
}

void ModelUnit::setDepthShadowCascadeMask(u32 mask) {
    mDepthShadowCascade = mask;

    const int material_num = getMaterialNum();
    for (int i = 0; i < material_num; ++i) {
        mFlags.set(Flag::Dirty);
        mMaterialInfo[i].mFlags |= 2;
    }
}

void ModelUnit::updateQueueInfo() {
    if (mFlags.isOn(Flag::Dirty)) {
        updateQueueInfo_();
        mFlags.reset(Flag::Dirty);
    }
}

// NON_MATCHING: register allocation and one extra reload of the material info base pointer (the
// original keeps the post-incremented pointer across the flag test); the logic is identical.
void ModelUnit::updateQueueInfo_() {
    mCullingId = 0;
    mQueueFlags = 0;
    mRenderOptionFlags = 0;

    const int material_num = getMaterialNum();
    for (int m = 0; m < material_num; ++m) {
        if (mMaterialInfo[m].mFlags & 2) {
            updateQueueInfo_(m);
            mMaterialInfo[m].mFlags &= ~static_cast<u16>(2);
        }

        if ((mMaterialInfo[m].mRenderOptionMask & 0x40) == 0) {
            if (mMaterialInfo[m].mFlags & 1)
                mQueueFlags |= 4;
            if (mMaterialInfo[m].mFlags & 0x10)
                mQueueFlags |= 8;
            if (mMaterialInfo[m].mRenderOptionMask & 0xc)
                mQueueFlags |= 0x10;
            if (mMaterialInfo[m].mRenderOptionMask & 0x10)
                mQueueFlags |= 1;
            if (mMaterialInfo[m].mFlags & 0x20)
                mQueueFlags |= 0x20;
            if (mMaterialInfo[m].mFlags & 0x40)
                mQueueFlags |= 0x40;
            if (mMaterialInfo[m].mFlags & 0x80)
                mQueueFlags |= 0x80;
            if (mMaterialInfo[m].mFlags & 0x100)
                mQueueFlags |= 0x100;
        }

        for (int v = 0; v < getViewNum(); ++v) {
            ViewMaterialInfo& view_info = mViewMaterialInfo[m * getViewNum() + v];
            mRenderOptionFlags |= view_info.mVisibleFlags;
            if (view_info.mShapeMask & 2)
                mQueueFlags |= 2;
        }

        for (int i = 0; i < 16; ++i) {
            if (mMaterialInfo[m].mUserQueueMask & (1 << i))
                mCullingId |= 1 << i;
        }
    }
}

void ModelUnit::setLodThreshold(float threshold, int view_index, int lod_index) {
    if (view_index == -1) {
        for (int v = 0; v < getViewNum(); ++v)
            mViewData[v].mLod.mLodThresholds[lod_index] = threshold;
    } else {
        mViewData[view_index].mLod.mLodThresholds[lod_index] = threshold;
    }
}

// NON_MATCHING: the two view data pointers are assigned to different registers and the address
// computation is scheduled differently; the logic is identical.
void ModelUnit::setReferenceLod(const ModelUnit& ref) {
    for (int v = 0; v < getViewNum(); ++v)
        mViewData[v].mViewInfo.mData = &ref.mViewData[v].mViewInfo.mFlag0;
}

int ModelUnit::getShapeSubMeshNum(int shape_idx) const {
    return getModelRenderUnit(shape_idx)->getSubMeshNum(0);
}

// NON_MATCHING: the queue index, the per-iteration loop bookkeeping and the flag registers are
// allocated differently in every instantiation, and a few address computations are scheduled
// differently.
template <bool B0, bool B1, bool B2, bool B3>
u32 ModelUnit::calcCulling_(ModelViewData* view_data, int num, ModelQueueResult* result,
                            ModelScene* scene, u32 visibility_mask, u32 opt, int lod,
                            const BranchArg& arg) {
    sead::Vector4f* bound = mUnitBoundPtr;

    u32 planar = 0;
    if (mQueueFlags & 1) {
        if (scene->getGI().isPlanarReflectionEnabled())
            planar = 2;
    }

    const int lod_num = (opt & 4) ? mNumLods : 1;

    int queue_index = 0;
    if (num >= 1) {
        bool first = true;
        for (int i = 0; i < num; ++i) {
            ModelViewData& data = view_data[i];
            if ((data.mVisibilityMask & visibility_mask) == 0)
                continue;

            ModelQueueResult* entry = &result[queue_index];
            const u32 render_flags = mRenderOptionFlags & data.mRenderOptionMask;
            agl::cull::ViewFrustumCulling* culling = data.mFrustumCulling[mFrustumCullingIndex];
            entry->mUnit = &data;
            entry->mRenderFlags = render_flags;
            entry->mMinDepth = -culling->mFarDistance;
            entry->mMaxDepth = 0.0f;
            entry->mOcclusionFlags = 0;
            entry->mLodLevel = 0;
            entry->mSortFlags = 0xffffffff;
            entry->mHasDrawObj = 0;
            entry->mCullingFlags = (1 << mFrustumCullingIndex) | planar |
                                   ((render_flags << 3) & 0x80) |
                                   ((render_flags & 0x20) ? 0x78 : 0);

            ModelViewLodData& lod_data = mViewData[data.mViewIndex];
            ModelViewInfo* view_info = &lod_data.mViewInfo;
            bool culled = false;

            if (mDrawArray) {
                bool ok;
                if (first)
                    ok = calcDrawArray_<true, B1, B2, B3>(entry, scene, opt, lod);
                else
                    ok = calcDrawArray_<false, B1, B2, B3>(entry, scene, opt, lod);
                first = false;
                if (!ok)
                    culled = true;
            } else {
                f32 lod_distance = sead::Mathf::maxNumber();
                f32 z = culling->mViewMatrix.m[2][0] * bound->x +
                        culling->mViewMatrix.m[2][1] * bound->y +
                        culling->mViewMatrix.m[2][2] * bound->z + culling->mViewMatrix.m[2][3];
                view_info->mValue2 = z;
                if (z < 0.0f)
                    lod_distance = -(bound->w * culling->mLodDistanceScale) / z;
                view_info->mValue = lod_distance;

                if (B1) {
                    if (!culling->isInsideExceptFar(reinterpret_cast<const sead::Vector3f&>(*bound),
                                                    bound->w, z)) {
                        entry->mCullingFlags &= ~(1u << mFrustumCullingIndex);
                    }
                    if (planar) {
                        agl::cull::ViewFrustumCulling* extra = data.mFrustumCulling[1];
                        f32 extra_z = extra->mViewMatrix.m[2][0] * bound->x +
                                      extra->mViewMatrix.m[2][1] * bound->y +
                                      extra->mViewMatrix.m[2][2] * bound->z +
                                      extra->mViewMatrix.m[2][3];
                        if (!extra->isInsideExceptFar(
                                reinterpret_cast<const sead::Vector3f&>(*bound), bound->w,
                                extra_z)) {
                            entry->mCullingFlags &= ~2u;
                        }
                    }
                }

                if (entry->mRenderFlags & 0x20) {
                    if (B2 && !B0) {
                        const int cascade = scene->getShadow().checkInsideAndUpdateBounding(
                            data.mViewIndex,
                            reinterpret_cast<const sead::Sphere<sead::Vector3f>&>(*bound), lod,
                            view_info->mValue, mDepthShadowCascade);
                        entry->mCullingFlags =
                            (entry->mCullingFlags & ~0x78u) | (static_cast<u32>(cascade) << 3);
                        entry->mRenderFlags |= static_cast<u32>(cascade) & 0xf;
                    } else {
                        entry->mRenderFlags |= (entry->mCullingFlags >> 3) & 0xf;
                    }
                }

                if (entry->mCullingFlags == 0 && !(mQueueFlags & 2)) {
                    entry->mCullingFlags = 0;
                    culled = true;
                } else {
                    view_info->calcLodLevel(
                        lod_num, lod_data.mLod, *culling,
                        reinterpret_cast<const sead::Sphere<sead::Vector3f>&>(*bound),
                        data.mDistance);
                    entry->mMinDepth = view_info->mValue2 + bound->w;
                    entry->mMaxDepth = view_info->mValue;
                    if (B3 && entry->mMinDepth < data.mDepthThreshold)
                        entry->mOcclusionFlags = 0x80000000;

                    if (B1) {
                        if (B3 && mQueueData != nullptr && entry->mOcclusionFlags == 0x80000000) {
                            mQueueData->mOcclusionViewMask |= data.mVisibilityMask;
                        }
                        if (entry->mMinDepth < data.mMinDepth ||
                            entry->mMaxDepth < data.mMaxDepth) {
                            entry->mSortFlags &= ~0x400000u;
                        }
                    }
                }
            }

            if (culled) {
                visibility_mask &= ~data.mVisibilityMask;
            } else {
                entry->mLodLevel = lod_data.mViewInfo.mFlag0;
                entry->mSortFlags =
                    ((entry->mCullingFlags << 26) | 0xf7ffffff) & entry->mSortFlags &
                    (((1u << mFrustumCullingIndex) & entry->mCullingFlags) ? ~0u : 0x8000000u);
                ++queue_index;
            }
            view_info->mLevel = entry->mCullingFlags;
        }
    }

    result[queue_index].mUnit = nullptr;
    return visibility_mask;
}

template u32 ModelUnit::calcCulling_<false, false, false, false>(ModelViewData*, int,
                                                                 ModelQueueResult*, ModelScene*,
                                                                 u32, u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<false, false, false, true>(ModelViewData*, int,
                                                                ModelQueueResult*, ModelScene*, u32,
                                                                u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<false, false, true, false>(ModelViewData*, int,
                                                                ModelQueueResult*, ModelScene*, u32,
                                                                u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<false, false, true, true>(ModelViewData*, int,
                                                               ModelQueueResult*, ModelScene*, u32,
                                                               u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<false, true, false, false>(ModelViewData*, int,
                                                                ModelQueueResult*, ModelScene*, u32,
                                                                u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<false, true, false, true>(ModelViewData*, int,
                                                               ModelQueueResult*, ModelScene*, u32,
                                                               u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<false, true, true, false>(ModelViewData*, int,
                                                               ModelQueueResult*, ModelScene*, u32,
                                                               u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<false, true, true, true>(ModelViewData*, int,
                                                              ModelQueueResult*, ModelScene*, u32,
                                                              u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<true, false, false, false>(ModelViewData*, int,
                                                                ModelQueueResult*, ModelScene*, u32,
                                                                u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<true, false, false, true>(ModelViewData*, int,
                                                               ModelQueueResult*, ModelScene*, u32,
                                                               u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<true, false, true, false>(ModelViewData*, int,
                                                               ModelQueueResult*, ModelScene*, u32,
                                                               u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<true, false, true, true>(ModelViewData*, int,
                                                              ModelQueueResult*, ModelScene*, u32,
                                                              u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<true, true, false, false>(ModelViewData*, int,
                                                               ModelQueueResult*, ModelScene*, u32,
                                                               u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<true, true, false, true>(ModelViewData*, int,
                                                              ModelQueueResult*, ModelScene*, u32,
                                                              u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<true, true, true, false>(ModelViewData*, int,
                                                              ModelQueueResult*, ModelScene*, u32,
                                                              u32, int, const BranchArg&);
template u32 ModelUnit::calcCulling_<true, true, true, true>(ModelViewData*, int, ModelQueueResult*,
                                                             ModelScene*, u32, u32, int,
                                                             const BranchArg&);

// NON_MATCHING: register allocation and instruction scheduling differ in every instantiation;
// every branch, count and value written is identical.
template <bool tFirst, bool tFrustum, bool tShadow, bool tOcclusionQuery>
bool ModelUnit::calcDrawArray_(ModelQueueResult* result, ModelScene* scene, u32 opt, int lod) {
    ModelUnitDrawArray* draw_array = mDrawArray;
    ModelDrawObj** draw_objs = static_cast<ModelDrawObj**>(draw_array->mDrawData);
    ModelViewData* view_data = result->mUnit;
    const u16 view_index = view_data->mViewIndex;
    agl::cull::ViewFrustumCulling* frustum_culling =
        view_data->mFrustumCulling[mFrustumCullingIndex];

    u32 culling_flags = result->mCullingFlags;
    result->mCullingFlags = 0;

    const int lod_num = (opt & 4) != 0 ? mNumLods : 1;

    ModelUnitDrawArray::DrawStream* draw_stream = draw_array->mNumDrawStreams > view_index ?
                                                      &draw_array->mDrawStreams[view_index] :
                                                      draw_array->mDrawStreams;
    ModelDrawObjStream& stream = draw_stream->mStream;
    stream.begin(sStoreDrawObjRecords & ~draw_array->isZSortEnabled(), sDrawObjStreamVisible, lod);

    const bool has_callback = static_cast<bool>(mCallback);
    ModelUnitCallbackArg arg;
    if (tFirst) {
        arg.mType = 1;
        arg.mUnit = this;
        arg.mDrawObj = nullptr;
        arg.mUserData = nullptr;
        arg.mViewIndex = -1;
    }

    sead::Vector3f bound_min;
    sead::Vector3f bound_max;

    const int count = draw_array->getSize();
    for (int i = 0; i < count; ++i) {
        ModelDrawObj* draw_obj = draw_objs[i];
        const sead::Vector3f& center = draw_obj->mOcclusionQuery.mCenter;
        const float radius = draw_obj->mOcclusionQuery.mRadius;

        if (tFirst) {
            if (has_callback && (draw_obj->mFlags & 4) != 0) {
                arg.mDrawObj = draw_obj;
                mCallback(arg);
            }

            if ((draw_obj->mFlags & 2) != 0 ||
                draw_array->mFlags.isOn(ModelUnitDrawArray::Flag::LocalMatrixUpdate)) {
                draw_obj->updateMtx(reinterpret_cast<const sead::Vector3f&>(*mUnitBoundPtr),
                                    mUnitBoundPtr->w, draw_array->mMatrix);
            }

            const sead::Vector3f obj_min(center.x - radius, center.y - radius, center.z - radius);
            const sead::Vector3f obj_max(center.x + radius, center.y + radius, center.z + radius);
            if (i == 0) {
                bound_min = obj_min;
                bound_max = obj_max;
            } else {
                bound_min.x = obj_min.x < bound_min.x ? obj_min.x : bound_min.x;
                bound_min.y = obj_min.y < bound_min.y ? obj_min.y : bound_min.y;
                bound_min.z = obj_min.z < bound_min.z ? obj_min.z : bound_min.z;
                bound_max.x = obj_max.x > bound_max.x ? obj_max.x : bound_max.x;
                bound_max.y = obj_max.y > bound_max.y ? obj_max.y : bound_max.y;
                bound_max.z = obj_max.z > bound_max.z ? obj_max.z : bound_max.z;
            }

            if (draw_obj->mDynamicEnvInfo != nullptr && (draw_obj->mFlags & 1) != 0 &&
                draw_obj->mShapeIndex != 0) {
                draw_obj->mDynamicEnvInfo->calcWorld(
                    scene, center, (mQueueFlags & 4) != 0, (mQueueFlags & 8) != 0, nullptr,
                    draw_obj->mUniformBlock->mGpuAddr +
                        draw_obj->mUniformBlock->mStride *
                            (draw_obj->mIndex * draw_obj->mNumRenderViews + draw_obj->mViewIndex));
            }
        }

        ModelViewInfo* view_info = &draw_obj->mViewInfos[view_index];
        view_info->mLevel = 0;

        if ((draw_obj->mFlags & 1) == 0)
            continue;
        if ((draw_obj->mShapeIndex & (1 << (view_index & 0x1f))) == 0)
            continue;

        const float depth = frustum_culling->mViewMatrix.m[2][0] * center.x +
                            frustum_culling->mViewMatrix.m[2][1] * center.y +
                            frustum_culling->mViewMatrix.m[2][2] * center.z +
                            frustum_culling->mViewMatrix.m[2][3];
        view_info->mValue2 = depth;
        float lod_distance = sead::Mathf::maxNumber();
        if (depth < 0.0f)
            lod_distance = -(radius * frustum_culling->mLodDistanceScale) / depth;
        view_info->mValue = lod_distance;

        if (!tFrustum || frustum_culling->isInsideExceptFar(center, radius, depth)) {
            if (tOcclusionQuery) {
                if (depth < view_data->mDepthThreshold) {
                    draw_obj->mOcclusionQuery.mValidMask |= view_data->mVisibilityMask;
                    result->mOcclusionFlags = 0x80000000;
                }
            }

            result->mMinDepth = sead::Mathf::max(result->mMinDepth, radius + depth);
            result->mMaxDepth = sead::Mathf::max(result->mMaxDepth, lod_distance);
        } else {
            culling_flags &= ~(1u << mFrustumCullingIndex);
        }

        if (tShadow) {
            if ((result->mRenderFlags & 0x20) != 0) {
                const int cascade = scene->getShadow().checkInsideAndUpdateBounding(
                    view_index, reinterpret_cast<const sead::Sphere<sead::Vector3f>&>(center), lod,
                    view_info->mValue, mDepthShadowCascade);
                culling_flags = (culling_flags & ~0x78u) | (static_cast<u32>(cascade) << 3);
            }
        }

        if (culling_flags != 0) {
            view_info->calcLodLevel(lod_num, mViewData[view_index].mLod, *frustum_culling,
                                    reinterpret_cast<const sead::Sphere<sead::Vector3f>&>(center),
                                    view_data->mDistance);
            view_info->mLevel = culling_flags;
            result->mCullingFlags |= culling_flags;
            stream.add(draw_obj, culling_flags, view_info->mFlag0);
            if ((draw_obj->mFlags & 8) != 0)
                result->mHasDrawObj = 1;
        }
    }

    if (tFirst) {
        draw_array->mBoundBox.setMin(bound_min);
        draw_array->mBoundBox.setMax(bound_max);
    }

    stream.end(lod);

    if ((result->mRenderFlags & 0x20) != 0)
        result->mRenderFlags |= (result->mCullingFlags >> 3) & 0xf;

    if (tFrustum && result->mCullingFlags == 0)
        return false;

    draw_array->sort(view_index);
    return true;
}

template bool ModelUnit::calcDrawArray_<false, false, false, false>(ModelQueueResult*, ModelScene*,
                                                                    u32, int);
template bool ModelUnit::calcDrawArray_<false, false, false, true>(ModelQueueResult*, ModelScene*,
                                                                   u32, int);
template bool ModelUnit::calcDrawArray_<false, false, true, false>(ModelQueueResult*, ModelScene*,
                                                                   u32, int);
template bool ModelUnit::calcDrawArray_<false, false, true, true>(ModelQueueResult*, ModelScene*,
                                                                  u32, int);
template bool ModelUnit::calcDrawArray_<false, true, false, false>(ModelQueueResult*, ModelScene*,
                                                                   u32, int);
template bool ModelUnit::calcDrawArray_<false, true, false, true>(ModelQueueResult*, ModelScene*,
                                                                  u32, int);
template bool ModelUnit::calcDrawArray_<false, true, true, false>(ModelQueueResult*, ModelScene*,
                                                                  u32, int);
template bool ModelUnit::calcDrawArray_<false, true, true, true>(ModelQueueResult*, ModelScene*,
                                                                 u32, int);
template bool ModelUnit::calcDrawArray_<true, false, false, false>(ModelQueueResult*, ModelScene*,
                                                                   u32, int);
template bool ModelUnit::calcDrawArray_<true, false, false, true>(ModelQueueResult*, ModelScene*,
                                                                  u32, int);
template bool ModelUnit::calcDrawArray_<true, false, true, false>(ModelQueueResult*, ModelScene*,
                                                                  u32, int);
template bool ModelUnit::calcDrawArray_<true, false, true, true>(ModelQueueResult*, ModelScene*,
                                                                 u32, int);
template bool ModelUnit::calcDrawArray_<true, true, false, false>(ModelQueueResult*, ModelScene*,
                                                                  u32, int);
template bool ModelUnit::calcDrawArray_<true, true, false, true>(ModelQueueResult*, ModelScene*,
                                                                 u32, int);
template bool ModelUnit::calcDrawArray_<true, true, true, false>(ModelQueueResult*, ModelScene*,
                                                                 u32, int);
template bool ModelUnit::calcDrawArray_<true, true, true, true>(ModelQueueResult*, ModelScene*, u32,
                                                                int);

// NON_MATCHING: register allocation and instruction scheduling differ in every instantiation;
// every branch, queue index and value written is identical.
template <bool tShapeCulling, bool tShadowCascade>
void ModelUnit::pushBackQueue_(ModelQueueResult* result, ModelScene* scene, int lod) {
    for (ModelQueueResult* entry = result; entry->mUnit != nullptr; ++entry) {
        ModelViewData* view_data = entry->mUnit;
        const int view_index = view_data->mViewIndex;
        const u32 culling_mask = ((1u << mFrustumCullingIndex) | 2u) & entry->mCullingFlags;

        for (int i = 0; i < mNumVisibleRenderUnits; ++i) {
            ModelRenderUnit* render_unit = mVisibleRenderUnits[i];
            const u32 pass_priority = render_unit->getPassPriority();
            const f32 depth = entry->mMinDepth + static_cast<f32>(i) * 0.0001f;
            const ViewMaterialInfo& view_material =
                mViewMaterialInfo[getViewNum() * render_unit->getMaterialIndex() + view_index];
            // Each shape has three sort nodes per view: the node of the main render queue, the
            // node of the translucent z pre-pass queue and the node of the z pre-pass queues.
            ModelRenderUnitSortNode* nodes =
                &mViewData[view_index].mSortNodes[render_unit->getShapeIndex() * 3];

            // The node of the translucent z pre-pass queue of the view.
            const u32 visible_flags = view_material.mVisibleFlags;
            if (visible_flags != 0) {
                u32 render_flags = entry->mRenderFlags & visible_flags;
                if (render_flags != 0) {
                    if (tShadowCascade && (render_flags & 0x20) != 0) {
                        render_flags = calcShadowCascade(view_index, render_unit,
                                                         &scene->getShadow(), render_flags, lod);
                    }
                    if (render_flags != 0) {
                        ModelRenderUnitSortNode* node = &nodes[1];
                        node->mUnit = render_unit;
                        node->mFlags = render_flags;
                        node->mXluZPrePassIndex = 0xffff;
                        node->mRenderStateBit = render_unit->getRenderStateBit();
                        node->mSubMeshIndex = static_cast<u8>((render_unit->getType() << 2) |
                                                              (entry->mLodLevel << 4));
                        node->mPriority = pass_priority;
                        node->mDepth = depth;
                        view_data
                            ->mRenderQueues[static_cast<s32>(
                                ModelSceneContext::QueueType::XluZPrePass)]
                            .push(node);
                    }
                }
            }

            const u16 shape_mask = view_material.mShapeMask;
            const bool is_opaque = (shape_mask & 8) != 0;
            if ((shape_mask & 0x5) != 0) {
                if (tShapeCulling) {
                    // The unit bound is inside both frustums if the unit was culled with the
                    // planar view; otherwise the shape has to be checked against the frustum.
                    const bool in_frustum = (culling_mask & (1u << mFrustumCullingIndex)) != 0;
                    f32 lod_distance;
                    const bool shape_inside = render_unit->calcViewFrustumCulling(
                        view_index, mFrustumCullingIndex, entry->mLodLevel,
                        *view_data->mFrustumCulling[mFrustumCullingIndex],
                        *view_data->mViewVolumes[mFrustumCullingIndex], &lod_distance);
                    if ((culling_mask & 2u) == 0 && !(in_frustum && shape_inside))
                        continue;
                } else if (culling_mask == 0) {
                    continue;
                }

                const u32 cull_flags = view_material.mShapeCullingMask & entry->mSortFlags;

                // The main render queue of the shape.
                if ((shape_mask & 0x1) != 0) {
                    ModelRenderUnitSortNode* node = &nodes[0];
                    node->mUnit = render_unit;
                    node->mFlags = cull_flags;
                    node->mXluZPrePassIndex = 0xffff;
                    node->mRenderStateBit = render_unit->getRenderStateBit();
                    node->mSubMeshIndex =
                        static_cast<u8>((render_unit->getType() << 2) | (entry->mLodLevel << 4));
                    node->mPriority = entry->mOcclusionFlags | pass_priority;
                    node->mDepth = depth;
                    const auto queue_type = is_opaque ? ModelSceneContext::QueueType::Opa :
                                                        ModelSceneContext::QueueType::Xlu;
                    view_data->mRenderQueues[static_cast<s32>(queue_type)].push(node);
                }

                // The z pre-pass queues of the shape.
                if ((shape_mask & 0x4) != 0 || entry->mHasDrawObj != 0) {
                    ModelRenderUnitSortNode* node = &nodes[2];
                    node->mUnit = render_unit;
                    // Render option 0x16 selects how the node is sorted in the pre-pass.
                    if ((mMaterialInfo[render_unit->getMaterialIndex()].mRenderOptionMask &
                         (1u << 0x16)) != 0) {
                        node->mFlags = (cull_flags & 0xdfdfffff) | 0x200000;
                    } else {
                        node->mFlags = cull_flags | 0x20000000;
                    }
                    node->mXluZPrePassIndex = 0xffff;
                    node->mRenderStateBit = render_unit->getRenderStateBit();
                    node->mSubMeshIndex =
                        static_cast<u8>((render_unit->getType() << 2) | (entry->mLodLevel << 4));
                    node->mPriority = entry->mOcclusionFlags | pass_priority;
                    node->mDepth = depth;
                    ModelRenderQueue& queue = is_opaque ? view_data->mXluZPrePass.mOpaQueue :
                                                          view_data->mXluZPrePass.mXluQueue;
                    queue.push(node);
                }
            } else if ((shape_mask & 0x2) != 0) {
                // The shape is only queued for the z pre-pass of the main queue.
                ModelRenderUnitSortNode* node = &nodes[0];
                node->mUnit = render_unit;
                node->mFlags = 0x20000000;
                node->mXluZPrePassIndex = 0xffff;
                node->mRenderStateBit = render_unit->getRenderStateBit();
                node->mSubMeshIndex = static_cast<u8>(render_unit->getType() << 2);
                node->mPriority = pass_priority;
                node->mDepth = 0.0f;
                const auto queue_type = is_opaque ? ModelSceneContext::QueueType::OpaZPrePass :
                                                    ModelSceneContext::QueueType::OpaBlend;
                view_data->mRenderQueues[static_cast<s32>(queue_type)].push(node);
            }
        }
    }
}

template void ModelUnit::pushBackQueue_<false, false>(ModelQueueResult*, ModelScene*, int);
template void ModelUnit::pushBackQueue_<false, true>(ModelQueueResult*, ModelScene*, int);
template void ModelUnit::pushBackQueue_<true, false>(ModelQueueResult*, ModelScene*, int);
template void ModelUnit::pushBackQueue_<true, true>(ModelQueueResult*, ModelScene*, int);

}  // namespace gsys
