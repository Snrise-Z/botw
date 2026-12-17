#include "gsys/gsysModelNW.h"

#include <detail/aglPrivateResource.h>
#include <g3d/aglMaterialObj.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
// The model and skeleton objects come from the NintendoWare repository, which declares the g3d
// calculations that gsys drives and keeps nn::util::MathTypes consistent with them. The material
// object is only declared by the NintendoSDK headers; gsys needs it for the size of the material
// array of the model object.
#include <nn/g3d/MaterialObj.h>
#include <nn/g3d/MaterialObjData.h>
#include <nn/g3d/g3d_ShapeObj.h>
#include <nn/g3d/g3d_SkeletonObj.h>
#include <nn/g3d/g3d_Sphere.h>
#include <prim/seadSafeString.h>

#include "gsys/gsysG3dResMaterialEx.h"
#include "gsys/gsysModelDynamicEnvInfo.h"
#include "gsys/gsysModelRenderState.h"
#include "gsys/gsysModelUnitDrawArray.h"
#include "nn/g3d/ModelObjResView.h"
#include "nn/g3d/ModelObjView.h"
#include "nn/g3d/ResMaterialData.h"
#include "nn/g3d/ResModelData.h"

namespace gsys {

namespace {

/// Returns the gsys extension that is attached to the material at \a material_idx.
const G3dResMaterialEx* getMaterialEx(const nn::g3d::ModelObj& model_obj, int material_idx) {
    const auto* view = reinterpret_cast<const nn::g3d::ModelObjView*>(&model_obj);
    const auto* data =
        reinterpret_cast<const nn::g3d::MaterialObjData*>(&view->mMaterials[material_idx]);
    return static_cast<const G3dResMaterialEx*>(data->mResMaterial->mEx);
}

}  // namespace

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
    const auto* view = reinterpret_cast<const nn::g3d::ModelObjView*>(getModelObj());
    agl::g3d::MaterialObj::ClearTexture(&view->mMaterials[material_idx]);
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

void ModelNW::forceCalcDrawSetup() {
    calcBounding_();
    calcGPUSkinning_();
    mModelObj.CalculateMaterial(getLodLevel());
}

void ModelNW::calcGPUSkinning_() {
    mModelObj.CalculateSkeleton(getLodLevel());
    mModelObj.CalculateShape(getLodLevel());
}

// NON_MATCHING: the two bound pointers are loaded in the opposite order, and the unit bound is
// written as one wide store plus a pair store instead of two word stores plus a pair store; the
// same bounds are computed and written.
void ModelNW::calcBounding_() {
    mFlags &= ~2;

    if (mNumVisibleRenderUnits == 0)
        return;

    auto* model_obj_view = reinterpret_cast<nn::g3d::ModelObjView*>(&mModelObj);
    nn::g3d::Sphere* bound_sphere = model_obj_view->mBoundSphere;
    const nn::g3d::SkeletonObj* skeleton = model_obj_view->mSkeleton;

    for (int i = 0; i < mNumVisibleRenderUnits; ++i) {
        const ModelRenderUnit* render_unit = mVisibleRenderUnits[i];
        nn::g3d::ModelObjView::Shape& shape_view =
            model_obj_view->mShapes[render_unit->getShapeIndex()];
        auto* shape = reinterpret_cast<nn::g3d::ShapeObj*>(&shape_view);

        shape->CalculateBounding(skeleton, 0);

        const nn::g3d::Sphere* shape_bound = shape_view.mBoundSphere;
        if (i > 0)
            bound_sphere->Merge(*bound_sphere, *shape_bound);
        else
            *bound_sphere = *shape_bound;

        if (mAttributeFlags.isOn(Attribute::ShapeCulling)) {
            const int sub_mesh_num = shape_view.mResShape->mLod;
            for (int j = 0; j < sub_mesh_num; ++j)
                shape->CalculateSubMeshBounding(skeleton, j);
        }
    }

    *mUnitBoundPtr = sead::Vector4f(bound_sphere->mPosition.x, bound_sphere->mPosition.y,
                                    bound_sphere->mPosition.z, bound_sphere->mRadius);

    if (mQueueData != nullptr)
        mQueueData->mUnitBound = *mUnitBoundPtr;
}

const agl::lght::LocalLightMapObj* ModelNW::getReferenceLocalLightMapObj() const {
    if (!mDynamicEnvInfo)
        return nullptr;
    return mDynamicEnvInfo->getReferenceLocalLightMapObj();
}

ModelRenderUnit* ModelNW::getModelRenderUnit(int idx) {
    return mRenderUnits[idx];
}

const ModelRenderUnit* ModelNW::getModelRenderUnit(int idx) const {
    return mRenderUnits[idx];
}

// NON_MATCHING: the temporaries of the material lookup and of the option bit are allocated to
// different registers and the jump table address is loaded before the material pointer; the
// values that are computed are identical.
bool ModelNW::isDefaultRenderOptionEnabled(int material_idx, ModelEnum::RenderOption option) const {
    const u32 option_index = static_cast<u32>(option);
    bool enabled = (mMaterialInfo[material_idx].mRenderOptionMask & (1u << option_index)) != 0;

    // The options that the switch does not list, as well as the options that come after the last
    // one with a resource default, keep the value that was set from code.
    const G3dResMaterialEx* material = getMaterialEx(mModelObj, material_idx);
    switch (option_index) {
    case 0:
        enabled = (material->getRenderState().getRenderInfoBoolFlags() &
                   (1u << static_cast<u32>(ModelEnum::RenderInfoBool::StaticDepthShadow))) != 0;
        break;
    case 1:
        enabled = (material->getRenderState().getRenderInfoBoolFlags() &
                   (1u << static_cast<u32>(ModelEnum::RenderInfoBool::StaticDepthShadowOnly))) != 0;
        break;
    case 2:
        enabled = (material->getRenderState().getRenderInfoBoolFlags() &
                   (1u << static_cast<u32>(ModelEnum::RenderInfoBool::CubeMap))) != 0;
        break;
    case 3:
        enabled = (material->getRenderState().getRenderInfoBoolFlags() &
                   (1u << static_cast<u32>(ModelEnum::RenderInfoBool::CubeMapOnly))) != 0;
        break;
    case 4:
        enabled = (material->getRenderState().getRenderInfoBoolFlags() &
                   (1u << static_cast<u32>(ModelEnum::RenderInfoBool::DynamicReflection))) != 0;
        break;
    case 7:
        // The material is drawn in the translucent water pass.
        enabled = material->getRenderState().getPassType() ==
                  static_cast<u8>(ModelEnum::PassType::XluWater);
        break;
    case 8:
        enabled = (material->getFlags() & 0x4) != 0;
        break;
    case 10:
        enabled = (material->getFlags() & 0x80) != 0;
        break;
    case 12:
        enabled = (material->getFlags() & 0x100) != 0;
        break;
    case 13:
        enabled = (material->getFlags() & 0x8) != 0;
        break;
    case 14:
        enabled = (material->getFlags() & 0x10) != 0;
        break;
    case 15:
        enabled = (material->getFlags() & 0x20) != 0;
        break;
    case 17:
        enabled = (material->getFlags() & 0x400) != 0;
        break;
    case 18:
        enabled = (material->getFlags() & 0x200) != 0;
        break;
    case 19:
        enabled = (material->getFlags() & 0x800) != 0;
        break;
    case 20:
        enabled = (material->getFlags() & 0x1000) != 0;
        break;
    case 21:
        enabled = (material->getFlags() & 0x2000) != 0;
        break;
    }
    return enabled;
}

// NON_MATCHING: the option test is if-converted into a single bit mask and the test of the view
// option mask is scheduled into the fall-through path; the same flags are tested and the returned
// values are identical.
bool ModelNW::isDefaultRenderViewOptionEnabled(int material_idx, ModelEnum::RenderViewOption option,
                                               int view_index) const {
    const G3dResMaterialEx* material = getMaterialEx(mModelObj, material_idx);

    const int view_num = getViewNum();
    const ViewMaterialInfo& info = mViewMaterialInfo[material_idx * view_num + view_index];
    bool enabled = (info.mRenderViewOptionMask & (1u << static_cast<u32>(option))) != 0;

    switch (static_cast<u32>(option)) {
    case 0:
        enabled = (material->getRenderState().getRenderInfoBoolFlags() &
                   (1u << static_cast<u32>(ModelEnum::RenderInfoBool::DynamicDepthShadow))) != 0;
        break;
    case 1:
        enabled =
            (material->getRenderState().getRenderInfoBoolFlags() &
             (1u << static_cast<u32>(ModelEnum::RenderInfoBool::DynamicDepthShadowOnly))) != 0;
        break;
    }
    return enabled;
}

// NON_MATCHING: the bitwise complement of the user uniform block bit is emitted as an 8-bit xor
// instead of a full-width not before the and; the computed mask is identical.
void ModelNW::setUserUniformBlock(int index, agl::UniformBlock* block) {
    if (mUserUniformBlocks[index] == block)
        return;

    mUserUniformBlocks[index] = block;

    const int shape_num = getShapeNum();
    if (shape_num < 1)
        return;

    const int bit = 1 << index;
    for (int i = 0; i < shape_num; ++i) {
        if (block)
            mRenderUnits[i]->mUserUniformBlockMask |= bit;
        else
            mRenderUnits[i]->mUserUniformBlockMask &= ~bit;
    }
}

bool ModelNW::check(BoolType type) const {
    switch (type) {
    case BoolType::SkeletalAnimation:
        return (mFlags & 0x40) != 0;
    case BoolType::LocalMatrixUpdate:
        return (mFlags & 0x20) != 0;
    default:
        return false;
    }
}

void ModelNW::drawDetail(agl::DrawContext* context) const {
    // The detail text is only used by the debug viewer, which is not present in the release build.
    sead::FormatFixedSafeString<1024> detail(
        "%s L:%d %d-%d W:%d-%d B:%d-%d M(W):%d-%d", getName().cstr(), (mDetailFlags >> 6) & 1,
        (mDetailFlags >> 7) & 1, (mDetailFlags >> 8) & 1, mDetailFlags & 1, (mDetailFlags >> 1) & 1,
        (mDetailFlags >> 2) & 1, (mDetailFlags >> 3) & 1, (mDetailFlags >> 4) & 1,
        (mDetailFlags >> 5) & 1);
}

void ModelNW::edit(const G3dResModelEx* model) {
    if (model) {
        const auto* res_model =
            reinterpret_cast<const nn::g3d::ModelObjResView*>(&mModelObj)->mResModel;
        if (reinterpret_cast<const nn::g3d::ResModelData*>(res_model)->mEx != model)
            return;
    }

    mFlags |= 0x80;

    sead::Heap* heap = agl::detail::PrivateResource::instance()->getDebugHeap();
    for (int i = 0; i < getMaterialNum(); ++i)
        setUpMaterialAndShape(i, heap);

    syncResource();

    mDisplayListDirtyMask = calcMaterialDirtyMask();

    if (mDrawArray)
        mDrawArray->reset_();
}

}  // namespace gsys
