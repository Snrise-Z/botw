#include "gsys/gsysModelNW.h"

#include <detail/aglPrivateResource.h>
#include <driver/aglGraphicsDriverMgr.h>
#include <g3d/aglMaterialObj.h>
#include <g3d/aglModelShaderAttribute.h>
#include <g3d/aglShapeObj.h>
#include <g3d/aglVertexFormatInfo.h>
#include <heap/seadHeap.h>
#include <heap/seadHeapMgr.h>
// The model and skeleton objects come from the NintendoWare repository, which declares the g3d
// calculations that gsys drives and keeps nn::util::MathTypes consistent with them. The material
// object is included through its legacy NintendoSDK path, which forwards to the NintendoWare
// definition; gsys needs it for the size of the material array of the model object.
#include <nn/g3d/MaterialObj.h>
#include <nn/g3d/MaterialObjData.h>
#include <nn/g3d/g3d_Aabb.h>
#include <nn/g3d/g3d_ResMesh.h>
#include <nn/g3d/g3d_ShapeObj.h>
#include <nn/g3d/g3d_SkeletonObj.h>
#include <nn/g3d/g3d_Sphere.h>
#include <nn/g3d/g3d_SubMeshRange.h>
#include <prim/seadSafeString.h>

#include <nn/g3d/g3d_ResMaterialData.h>
#include <nn/g3d/g3d_ResModelData.h>
#include <nn/g3d/g3d_ResVertex.h>
#include <nn/g3d/g3d_SkeletonData.h>
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "gsys/gsysG3dResMaterialEx.h"
#include "gsys/gsysG3dResShapeEx.h"
#include "gsys/gsysModelDynamicEnvInfo.h"
#include "gsys/gsysModelEnvInfo.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelRenderState.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelShaderAttributeData.h"
#include "gsys/gsysModelSharedResource.h"
#include "gsys/gsysModelUnitDrawArray.h"
#include "gsys/gsysModelViewData.h"

namespace nn::g3d {

// Like ICalculateBlendWeightCallback, this stateless interface declares a pure virtual
// destructor without a definition. ModelNW has no callback-base cleanup of its own.
ICalculateWorldCallback::~ICalculateWorldCallback() = default;

}  // namespace nn::g3d

namespace gsys {

namespace {

/// Returns the gsys extension that is attached to the material at \a material_idx.
const G3dResMaterialEx* getMaterialEx(const nn::g3d::ModelObj& model_obj, int material_idx) {
    const auto* data =
        reinterpret_cast<const nn::g3d::MaterialObjData*>(&model_obj.GetMaterials()[material_idx]);
    return static_cast<const G3dResMaterialEx*>(data->mResMaterial->mEx);
}

/// Updates the packed visibility bit and returns its previous value for change notification.
bool setVisibilityBit(u32* flags, int index, bool visible) {
    u32& word = flags[index >> 5];
    const int shift = index & 31;
    const u32 mask = 1u << shift;
    const u32 value = static_cast<u32>(visible) << shift;
    const bool previous = (word & mask) != 0;
    word = (word & ~mask) | value;
    return previous;
}

/// The shader slots of the vertex position and of the two bone index and bone weight streams that
/// the bounds of a skinned shape are calculated from.
const int cBoundVertexAttributeSlot[5] = {0, 6, 7, 4, 5};

/// Returns the \a index -th component of a four-float vector.
f32 getVectorComponent(const sead::Vector4f& vector, int index) {
    return reinterpret_cast<const f32*>(&vector)[index];
}

/// Returns \a point transformed by \a matrix.
sead::Vector3f transformPoint(const sead::Matrix34f& matrix, const sead::Vector3f& point) {
    return sead::Vector3f(matrix.m[0][0] * point.x + matrix.m[0][1] * point.y +
                              matrix.m[0][2] * point.z + matrix.m[0][3],
                          matrix.m[1][0] * point.x + matrix.m[1][1] * point.y +
                              matrix.m[1][2] * point.z + matrix.m[1][3],
                          matrix.m[2][0] * point.x + matrix.m[2][1] * point.y +
                              matrix.m[2][2] * point.z + matrix.m[2][3]);
}

/// Grows the box that \a min and \a max describe so that it contains \a point.
void expandBounds(sead::Vector3f& min, sead::Vector3f& max, const sead::Vector3f& point) {
    // The comparisons deliberately keep the accumulated value when a component of the point is
    // not a number, which is what the original does.
    min.x = sead::Mathf::min(point.x, min.x);
    min.y = sead::Mathf::min(point.y, min.y);
    min.z = sead::Mathf::min(point.z, min.z);
    max.x = sead::Mathf::max(point.x, max.x);
    max.y = sead::Mathf::max(point.y, max.y);
    max.z = sead::Mathf::max(point.z, max.z);
}

/// Converts a bone world matrix the skeleton stores into the sead matrix the bone callback works
/// with. The skeleton stores the affine matrix with four-float rows, the layout the SDK's bounding
/// and shape calculations read it as; the transpose moves the linear part and the translation into
/// the row-vector layout sead uses. The fourth element of every row is padding and is not copied.
template <typename RowMajorMatrix>
void copyMtxFromNn(sead::Matrix34f* dst, const RowMajorMatrix& src) {
    const sead::Vector4f row0(src.m[0][0], src.m[0][1], src.m[0][2], src.m[0][3]);
    const sead::Vector4f row1(src.m[1][0], src.m[1][1], src.m[1][2], src.m[1][3]);
    const sead::Vector4f row2(src.m[2][0], src.m[2][1], src.m[2][2], src.m[2][3]);
    const sead::Vector4f row3(src.m[3][0], src.m[3][1], src.m[3][2], src.m[3][3]);

    dst->m[0][0] = row0.x;
    dst->m[0][1] = row1.x;
    dst->m[0][2] = row2.x;
    dst->m[0][3] = row3.x;
    dst->m[1][0] = row0.y;
    dst->m[1][1] = row1.y;
    dst->m[1][2] = row2.y;
    dst->m[1][3] = row3.y;
    dst->m[2][0] = row0.z;
    dst->m[2][1] = row1.z;
    dst->m[2][2] = row2.z;
    dst->m[2][3] = row3.z;
}

/// Writes a bone world matrix the bone callback changed back into the layout the skeleton stores;
/// it is the transpose of copyMtxFromNn(). The padding of the skeleton's rows is cleared.
template <typename RowMajorMatrix>
void copyMtxToNn(RowMajorMatrix* dst, const sead::Matrix34f& src) {
    auto& matrix = *dst;
    const sead::Vector4f row0 = src.getRow(0);
    const sead::Vector4f row1 = src.getRow(1);
    const sead::Vector4f row2 = src.getRow(2);

    matrix.m[0][0] = row0.x;
    matrix.m[1][0] = row0.y;
    matrix.m[2][0] = row0.z;
    matrix.m[3][0] = row0.w;
    matrix.m[0][1] = row1.x;
    matrix.m[1][1] = row1.y;
    matrix.m[2][1] = row1.z;
    matrix.m[3][1] = row1.w;
    matrix.m[0][2] = row2.x;
    matrix.m[1][2] = row2.y;
    matrix.m[2][2] = row2.z;
    matrix.m[3][2] = row2.w;

    matrix.m[0][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[2][3] = 0.0f;
    matrix.m[3][3] = 0.0f;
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

ModelNW::ModelNW() {
    mAttributeFlags.set(Attribute::ViewFrustrumCulling);
    mAttributeFlags.set(Attribute::LodCalculation);
}

ModelNW::~ModelNW() {
    if (auto* callback = ModelMgr::instance()->getCallback())
        callback->onRemoveModelUnitNW(this);

    const int shape_num = mModelObj.GetNumShapes();
    for (int i = 0; i < shape_num; ++i)
        delete mRenderUnits[i];
    delete mDynamicEnvInfo;

    // CreateArg can supply an animation owned by another model unit.
    if (mAutoAnimation && mAutoAnimation->mModel == this)
        delete mAutoAnimation;

    if (mBlockBuffer.isValid()) {
        mModelObj.CleanupBlockBuffer(agl::driver::GraphicsDriverMgr::instance()->getDevice());
        mBlockBuffer.deleteGPUMemBlock();
    }
    // The render unit pointer array shares the model object's allocation.
    if (mModelObj.m_Buffer)
        operator delete(mModelObj.m_Buffer);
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

void ModelNW::setShapeInstanceValue(float value) {
    for (int i = 0; i < getShapeNum(); ++i) {
        auto* shape = &mModelObj.GetShapes()[i];
        for (int view = 0; view < getViewNum(); ++view) {
            for (int buffer = 0; buffer < mBufferNum; ++buffer) {
                void* data = agl::g3d::ShapeObj::Map(shape, view, buffer);
                const float instance_value = value;
                ModelSharedResource::instance()->mInstanceUBO.setData_(data, 2, &instance_value, 0,
                                                                       1);
                agl::g3d::ShapeObj::FlushAndUnmap(shape, view, buffer);
            }
        }
    }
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

void ModelNW::setDisplayListDirty(int shape_index) {
    mDisplayListDirtyMask = calcDisplayListDirtyMask();
    mRenderUnits[shape_index]->setDisplayListDirty();
}

void ModelNW::getMaterialUserData(ModelNW** model, u16* index, const void* user_data) {
    const auto* data = static_cast<const MaterialUserData*>(user_data);
    if (model)
        *model = data->mModel;
    if (index)
        *index = data->mMaterialIndex;
}

// NON_MATCHING: the compiler materialises the address of mFlags before updating it and folds the
// cleared bit into a different immediate; the flags end up holding the same values.
void ModelNW::setCallbackBoneIndex(int bone_index) {
    nn::g3d::SkeletonObj* skeleton = mModelObj.GetSkeleton();

    if (bone_index != -1 && mBoneCallback) {
        skeleton->mCalcWorldCallback = this;
        mFlags |= Flag_CalcWorldCallback | Flag_SkeletalAnimation;
    } else {
        skeleton->mCalcWorldCallback = nullptr;
        mFlags &= ~Flag_CalcWorldCallback;
    }

    // The bone visibility animation is only played for a bone the skeleton actually has.
    skeleton->mBoneVisibilityAnimIndex = bone_index >= 0 && bone_index < skeleton->mBoneNum ?
                                             static_cast<u16>(bone_index) :
                                             static_cast<u16>(nn::g3d::ResBone::InvalidBoneIndex);
}

// NON_MATCHING: the compiler emits the two matrix transposes as scalar loads and stores instead of
// the vector shuffles and interleaved stores of the original; the transposed values are the same.
void ModelNW::Exec(nn::g3d::ICalculateWorldCallback::CallbackArg& arg,
                   nn::g3d::WorldMtxManip& world_mtx_manip) {
    // The callback writes the bone's matrix, so the optimization flags that let the skeleton skip
    // a zero rotation or translation no longer hold. The runtime bone flags share the bit layout
    // of the resource flags.
    *world_mtx_manip.mFlags &= ~static_cast<u32>(
        nn::g3d::ResBone::Flag_RotateZero | nn::g3d::ResBone::Flag_TranslateZero |
        nn::g3d::ResBone::Flag_HiRotateZero | nn::g3d::ResBone::Flag_HiTranslateZero);

    sead::Matrix34f matrix;
    copyMtxFromNn(&matrix, *world_mtx_manip.mMatrix);

    BoneCallbackArg bone_arg;
    bone_arg.mBoneIndex = *arg.mBoneIndex;
    bone_arg.mMatrix = &matrix;
    bone_arg.mScale = world_mtx_manip.mScale;

    mBoneCallback(&bone_arg);

    copyMtxToNn(world_mtx_manip.mMatrix, matrix);

    arg.mTargetBoneIndex = bone_arg.mBoneIndex;
    mFlags |= Flag_SkeletalAnimation;
}

void ModelNW::BoneVisibilityCallback(nn::g3d::ModelObj* obj, int bone_index) {
    ModelNW* model = static_cast<ModelNW*>(obj->m_UserData);
    model->gatherVisibleModelRenderUnit();
    // The visible set changed, so calcBounding() has to recalculate the bounds of the model.
    model->mFlags |= Flag_BoundsDirty;
}

void ModelNW::MaterialVisibilityCallback(nn::g3d::ModelObj* obj, int material_index) {
    ModelNW* model = static_cast<ModelNW*>(obj->m_UserData);
    model->gatherVisibleModelRenderUnit();
    // The visible set changed, so calcBounding() has to recalculate the bounds of the model.
    model->mFlags |= Flag_BoundsDirty;
}

void ModelNW::TextureChangeCallback(nn::g3d::MaterialObj* material, int material_index) {
    const auto* user_data = static_cast<const MaterialUserData*>(material->GetUserData());
    ModelNW* model = user_data->mModel;

    const int shape_num = model->getShapeNum();
    for (int i = 0; i < shape_num; ++i) {
        if (model->mRenderUnits[i]->mMaterialIndex != user_data->mMaterialIndex)
            continue;

        model->mDisplayListDirtyMask = model->calcDisplayListDirtyMask();
        model->mRenderUnits[i]->setDisplayListDirty();
    }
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

void* ModelNW::createSubMeshRangeBuffer(sead::Heap* heap) const {
    int count = 0;
    for (int i = 0; i < getShapeNum(); ++i) {
        const auto* shape = mModelObj.GetShapes()[i].GetResShape();
        count += getSubMeshRangeNum(shape->mLod, shape->mResMesh->subMeshCount);
    }
    return new (heap, 8) u8[count * sizeof(nn::g3d::SubMeshRange)]();
}

void ModelNW::setSubMeshRangeBufferVisible(int view_index, int shape_index, const bool* visible) {
    auto* info = mRenderUnits[shape_index]->mSubMeshInfo;
    if (!info)
        return;
    auto* range = info[view_index].mSubMeshRange;
    if (!range)
        return;

    range->mSubMeshIndex = 0;
    range->mSubMeshCount = 0;
    const int count = getShapeSubMeshNum(shape_index);
    for (int i = 0; i < count; ++i) {
        if (!visible || visible[i]) {
            if (range->mSubMeshCount == 0)
                range->mSubMeshIndex = u16(i);
            ++range->mSubMeshCount;
        } else if (range->mSubMeshCount != 0 || range->mSubMeshIndex != 0) {
            ++range;
            range->mSubMeshIndex = 0;
            range->mSubMeshCount = 0;
        }
        range->mLod = 0;
    }

    // The first empty range terminates the list of visible runs.
    if (range->mSubMeshCount != 0 || range->mSubMeshIndex != 0) {
        ++range;
        range->mSubMeshIndex = 0;
        range->mSubMeshCount = 0;
    }
}

void ModelNW::setSubMeshRangeBuffer(int view_index, void* buffer) {
    if (buffer) {
        auto* range = static_cast<nn::g3d::SubMeshRange*>(buffer);
        for (int i = 0; i < getShapeNum(); ++i) {
            if (auto* info = mRenderUnits[i]->mSubMeshInfo)
                info[view_index].mSubMeshRange = range;
            // Every shape has a slice, even if this render unit does not use sub-mesh culling.
            const auto* shape = mModelObj.GetShapes()[i].GetResShape();
            range += getSubMeshRangeNum(shape->mLod, shape->mResMesh->subMeshCount);
        }
    } else {
        for (int i = 0; i < getShapeNum(); ++i) {
            if (auto* info = mRenderUnits[i]->mSubMeshInfo)
                info[view_index].mSubMeshRange = nullptr;
        }
    }
}

void ModelNW::bind(const ModelScene* scene) {
    bool manager_changed = false;
    if (mLightMapMgr != scene->getGI().getLightMapMgr()) {
        mLightMapMgr = scene->getGI().getLightMapMgr();
        manager_changed = true;
    }

    const sead::Vector4f area_env(static_cast<f32>(scene->getEnv().getEnvMapIndex()), 0.0f, 0.0f,
                                  1.0f);
    if (mDynamicEnvInfo)
        mDynamicEnvInfo->mLightMapIndex = -1;

    const int material_num = getMaterialNum();
    for (int i = 0; i < material_num; ++i) {
        const auto* material = getMaterialEx(mModelObj, i);
        const int shape_num = getShapeNum();
        for (int j = 0; j < shape_num; ++j) {
            auto* unit = mRenderUnits[j];
            if (i != unit->mMaterialIndex)
                continue;

            ModelEnvInfo env;
            const auto* shape = mModelObj.GetShapes()[j].GetResShape();
            env.bind(scene, material, static_cast<const G3dResShapeEx*>(shape->mEx));
            if (unit->mEnvObjSetIndex != env.getEnvObjSetIndex())
                unit->mEnvObjSetIndex = s8(env.getEnvObjSetIndex());

            const bool maps_changed = unit->mLightMapIndices != env.getLightMapIndices();
            if (maps_changed)
                unit->mLightMapIndices = env.getLightMapIndices();
            if (manager_changed || maps_changed)
                setDisplayListDirty(j);

            // The model's dynamic lighting follows the first shape's diffuse light map.
            if (j == 0 && mDynamicEnvInfo)
                mDynamicEnvInfo->mLightMapIndex = env.getDiffuseLightMapIndex();
        }

        const int param = material->getParamIndex(G3dResMaterialEx::ParamIndex_AreaEnvData0);
        if (param != -1)
            setMaterialParamVector4f(i, param, area_env);
    }

    if (mDrawArray)
        mDrawArray->bind(scene);
}

void ModelNW::syncResource() {
    auto* skeleton = mModelObj.GetSkeleton();
    skeleton->SetShapeBoundUpdated(true);
    mBoneWorldMtxArray = skeleton->GetWorldMtxArray();
    mModelObj.m_UserData = this;
    mModelObj.mBoneVisibilityCallback = BoneVisibilityCallback;
    mModelObj.mMaterialVisibilityCallback = MaterialVisibilityCallback;
    mModelObj.SetTextureChangeCallback(TextureChangeCallback);
}

// NON_MATCHING: scalar copies replace the vector transpose. All twelve components and the four
// zeroes in the last column are written to the same world matrix.
void ModelNW::setBoneWorldMatrix(const sead::Matrix34f& matrix, int bone_idx) {
    mFlags |= Flag_BoundsDirty | Flag_LocalMatrixUpdate;
    auto* skeleton = mModelObj.GetSkeleton();
    skeleton->SetShapeBoundUpdated(true);
    copyMtxToNn(&skeleton->GetWorldMtxArray()[bone_idx], matrix);
}

// NON_MATCHING: the compiler extracts the three used columns with scalar loads instead of
// shuffling four vectors and storing the same three transposed rows.
void ModelNW::getBoneWorldMatrix(sead::Matrix34f* matrix, int bone_idx) const {
    auto* skeleton = mModelObj.GetSkeleton();
    skeleton->SetShapeBoundUpdated(true);
    copyMtxFromNn(matrix, skeleton->GetWorldMtxArray()[bone_idx]);
}

int ModelNW::searchBoneIndex(const sead::SafeString& bone_name) const {
    return getSkeletonObj()->GetRes()->FindBoneIndex(bone_name.cstr());
}

sead::SafeString ModelNW::getBoneName(int bone_idx) const {
    return getSkeletonObj()->GetRes()->GetBoneName(bone_idx);
}

int ModelNW::getBoneParentIndex(int bone_idx) const {
    return getSkeletonObj()->GetRes()->GetBone(bone_idx)->GetParentIndex();
}

// NON_MATCHING: the shift and mask are computed in a different order. The bone visibility word
// is still written before the callback is checked and notified of a changed bit.
void ModelNW::setBoneVisible(int bone_idx, bool visible) {
    const bool previous = setVisibilityBit(mModelObj.mBoneVisibilityFlags, bone_idx, visible);
    if (mModelObj.mBoneVisibilityCallback && previous != visible)
        mModelObj.mBoneVisibilityCallback(&mModelObj, bone_idx);
}

bool ModelNW::isBoneVisible(int bone_idx) const {
    return isVisibilityBitSet(mModelObj.mBoneVisibilityFlags, bone_idx);
}

int ModelNW::getMaterialNum() const {
    return mModelObj.GetNumMaterials();
}

// NON_MATCHING: register allocation and scheduling of the shift and mask differ; the material
// visibility word is updated before testing the same callback and change conditions.
void ModelNW::setMaterialVisible(int material_idx, bool visible) {
    const bool previous =
        setVisibilityBit(mModelObj.mMaterialVisibilityFlags, material_idx, visible);
    if (mModelObj.mMaterialVisibilityCallback && previous != visible)
        mModelObj.mMaterialVisibilityCallback(&mModelObj, material_idx);
}

bool ModelNW::isMaterialVisible(int material_idx) const {
    return isVisibilityBitSet(mModelObj.mMaterialVisibilityFlags, material_idx);
}

int ModelNW::getShapeNum() const {
    return mModelObj.GetNumShapes();
}

ModelRenderUnitNW* ModelNW::createRenderUnitNW(int shape_index, sead::Heap* heap) {
    return allocAndInitRenderUnitNW(shape_index, heap);
}

ModelRenderUnitNW* ModelNW::allocAndInitRenderUnitNW(int shape_index, sead::Heap* heap) {
    RenderUnitInitData init_data;
    init_data.mValid = false;
    auto* unit = createRenderUnit_(shape_index, &init_data, sizeof(ModelRenderUnitNW), heap);
    if (!unit)
        return nullptr;

    new (unit) ModelRenderUnitNW;
    if (!initRenderUnit_(unit, shape_index, init_data, heap))
        return nullptr;
    return unit;
}

void ModelNW::clearTexture(int material_idx) {
    agl::g3d::MaterialObj::ClearTexture(&getModelObj()->GetMaterials()[material_idx]);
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
    mFlags |= Flag_WorldMtxRequested;
    return reinterpret_cast<sead::Matrix34f*>(&mBoneWorldMtxArray[bone_idx]);
}

// NON_MATCHING: the shared early-return block is laid out before the tail call instead of at the
// end of the function; the condition is identical.
void ModelNW::calcBounding() {
    if ((mFlags & Flag_BoundsDirty) != 0 && mUnitBoundPtr != &mUnitBound)
        calcBounding_();
}

// NON_MATCHING: the compiler reverses the operands of the OR that merges the next buffer
// index into the packed LOD byte.
void ModelNW::postCalcWorld(const ModelScene* scene, u32 flags, u32, const ModelViewData*, int) {
    if (flags & 0x10) {
        mLodLevelNum = u8((mLodLevelNum & 0xfc) | ((getLodLevel() + 1) % mBufferNum));
        if (scene->isEnvSetApplied() || mDrawLodLevel == 0xff)
            mPreviousLodLevel = getLodLevel();
        else
            mPreviousLodLevel = mDrawLodLevel;
    }

    if (mDrawArray)
        mDrawArray->updateLocalMatrix((mFlags & Flag_LocalMatrixUpdate) != 0);
    calcBounding();
    mFlags &= ~Flag_LocalMatrixUpdate;

    if (mAutoAnimation) {
        mAutoAnimation->update_(this, scene->getFadeValue());
        if (mAutoAnimation->mSkeletalAnims.size() > 0)
            mFlags |= Flag_SkeletalAnimation;
    }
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

// NON_MATCHING: the compiler copies the frustum's view matrix into the transposed layout the
// skeleton expects as scalar loads and stores instead of the vector shuffles and interleaved
// stores of the original, and it loads the dirty mask before the lod level; the matrix passed to
// CalculateView and the dirty masks are identical.
void ModelNW::calcBeforeDraw(ModelScene* scene, const ModelViewData* model_view_data, int num) {
    // The lod level of the draw is only defined for a model that a view selected.
    mDrawLodLevel = mCullResult != 0 ? static_cast<u8>(getLodLevel()) : 0xff;

    if (mDrawArray == nullptr) {
        if (mModelObj.m_ShapeBufferSplit) {
            // A model whose shape buffers are split per view calculates its shapes for every view
            // that selected it.
            for (int i = 0; i < num; ++i) {
                const ModelViewData& view_data = model_view_data[i];
                if ((view_data.mVisibilityMask & mCullResult) == 0)
                    continue;

                const agl::cull::ViewFrustumCulling* culling =
                    view_data.mFrustumCulling[mFrustumCullingIndex];
                nn::util::neon::MatrixRowMajor4x3fType view_mtx;
                copyMtxToNn(&view_mtx, culling->mViewMatrix);
                mModelObj.CalculateView(view_data.mViewIndex, view_mtx, getLodLevel());
            }
        }

        calcGPUSkinning_();

        if (mDynamicEnvInfo != nullptr) {
            mDynamicEnvInfo->calcWorld(scene, mUnitBoundPtr->getCenter(), (mQueueFlags & 4) != 0,
                                       (mQueueFlags & 8) != 0, this, nullptr);
        }
    }

    // A buffer whose display list is dirty has to be rebuilt before the model is drawn.
    if (mDisplayListDirtyMask & (1 << getLodLevel())) {
        mDisplayListDirtyMask &= 0xf0;
        const int shape_num = getShapeNum();
        for (int i = 0; i < shape_num; ++i)
            mDisplayListDirtyMask |= mRenderUnits[i]->calcDisplayList(getLodLevel());
    }

    // The high nibble of the mask marks the lod levels whose materials are dirty; their parameters
    // have to be converted for the lod level again.
    if (mDisplayListDirtyMask & (1 << (getLodLevel() + 4))) {
        mDisplayListDirtyMask &= ~(1 << (getLodLevel() + 4));
        const int material_num = getMaterialNum();
        for (int i = 0; i < material_num; ++i)
            mModelObj.GetMaterials()[i].CalculateMaterial(getLodLevel());
    }
}

// NON_MATCHING: the compiler keeps the minimum and maximum of the bounds in vector registers and
// loads the float extremes from the constant pool, where the original keeps them in general
// purpose registers; it also extends the attribute format, offset and buffer index that the shader
// attribute accessors return, because their declared return types are narrower than the ones the
// original code was compiled with. The bounds that are calculated are identical.
void ModelNW::calcBoundAABB(sead::BoundBox3f* aabb, bool calc_skinned) const {
    if (mNumVisibleRenderUnits == 0) {
        aabb->setMin(sead::Vector3f::zero);
        aabb->setMax(sead::Vector3f::zero);
        return;
    }

    aabb->setUndef();

    nn::g3d::SkeletonObj* skeleton_obj = mModelObj.GetSkeleton();

    for (int i = 0; i < mNumVisibleRenderUnits; ++i) {
        const ModelRenderUnit* render_unit = mVisibleRenderUnits[i];
        const nn::g3d::ResShape* res_shape =
            mModelObj.GetShapes()[render_unit->getShapeIndex()].GetResShape();

        const f32 max_number = sead::Mathf::maxNumber();
        sead::Vector3f min(max_number, max_number, max_number);
        sead::Vector3f max(-max_number, -max_number, -max_number);

        if (res_shape->mShapeFlags == 0) {
            // The shape has no vertices to skin, so its bounds follow a single matrix of the
            // skeleton.
            skeleton_obj->SetShapeBoundUpdated(true);
            nn::g3d::Aabb shape_aabb;
            shape_aabb.Transform(res_shape->mBoundings[res_shape->mResMesh[0].subMeshCount],
                                 reinterpret_cast<const nn::util::neon::MatrixRowMajor4x3fType&>(
                                     skeleton_obj->GetWorldMtxArray()[res_shape->mBoundMtxIndex]));
            min = sead::Vector3f(shape_aabb.mMin.x, shape_aabb.mMin.y, shape_aabb.mMin.z);
            max = sead::Vector3f(shape_aabb.mMax.x, shape_aabb.mMax.y, shape_aabb.mMax.z);
        } else if (calc_skinned) {
            // The bounds of a skinned shape are calculated from the positions of its vertices,
            // which the bones of the skeleton transform.
            const auto* skeleton_data =
                reinterpret_cast<const nn::g3d::SkeletonData*>(skeleton_obj->GetRes());
            const s16* mtx_to_bone = skeleton_data->mMtxToBoneTable;
            const sead::Matrix34f* inv_model_mtx_array =
                reinterpret_cast<const sead::Matrix34f*>(skeleton_data->mInvModelMtxArray);

            auto* shape_ex = static_cast<G3dResShapeEx*>(res_shape->mEx);
            const agl::g3d::ModelShaderAttribute* shader_attribute =
                shape_ex->getAssignInfo(0)->mShaderAttribute;
            const auto* shader_attribute_data =
                reinterpret_cast<const agl::g3d::ModelShaderAttributeData*>(shader_attribute);

            int attribute_index[5];
            u32 attribute_format[5];
            const u8* attribute_data[5];
            u64 attribute_stride[5];
            const nn::gfx::detail::BufferImpl<nn::gfx::ApiVariationNvn8>* attribute_buffer[5];

            for (int k = 0; k < 5; ++k) {
                const int index =
                    shader_attribute->searchAttributeIndex(cBoundVertexAttributeSlot[k]);
                attribute_index[k] = index;
                if (index == -1)
                    continue;

                const u16 attribute_offset = shader_attribute->getAttributeOffset(index);
                attribute_format[k] = shader_attribute->getAttributeFormat(index);
                const u8 buffer_index = shader_attribute->getAttributeBufferIndex(index);
                attribute_buffer[k] = shader_attribute_data->mVertexBuffers[buffer_index].mBuffer;
                attribute_stride[k] = shader_attribute->getVertexBufferStride(buffer_index);
                attribute_data[k] =
                    static_cast<const u8*>(attribute_buffer[k]->Map()) + attribute_offset;
                attribute_buffer[k]->FlushMappedRange(
                    0, shader_attribute->getVertexBufferSize(buffer_index));
            }

            const int vertex_num = res_shape->mResVertex->mVertexCount;
            if (vertex_num > 0) {
                const int smooth_mtx_num = skeleton_data->mSmoothMtxCount;

                for (int v = 0; v < vertex_num; ++v) {
                    sead::Vector4f position(0.0f, 0.0f, 0.0f, 0.0f);
                    if (attribute_index[0] != -1)
                        agl::VertexFormatInfo::decodeVertexStreamValue(
                            &position, static_cast<agl::VertexStreamFormat>(attribute_format[0]),
                            attribute_data[0] + attribute_stride[0] * v);

                    sead::Vector4f bone_indices[2] = {sead::Vector4f(0.0f, 0.0f, 0.0f, 0.0f),
                                                      sead::Vector4f(0.0f, 0.0f, 0.0f, 0.0f)};
                    if (attribute_index[1] != -1)
                        agl::VertexFormatInfo::decodeVertexStreamValue(
                            &bone_indices[0],
                            static_cast<agl::VertexStreamFormat>(attribute_format[1]),
                            attribute_data[1] + attribute_stride[1] * v);
                    if (attribute_index[2] != -1)
                        agl::VertexFormatInfo::decodeVertexStreamValue(
                            &bone_indices[1],
                            static_cast<agl::VertexStreamFormat>(attribute_format[2]),
                            attribute_data[2] + attribute_stride[2] * v);

                    sead::Vector4f bone_weights[2] = {sead::Vector4f(0.0f, 0.0f, 0.0f, 0.0f),
                                                      sead::Vector4f(0.0f, 0.0f, 0.0f, 0.0f)};
                    if (attribute_index[3] != -1)
                        agl::VertexFormatInfo::decodeVertexStreamValue(
                            &bone_weights[0],
                            static_cast<agl::VertexStreamFormat>(attribute_format[3]),
                            attribute_data[3] + attribute_stride[3] * v);
                    if (attribute_index[4] != -1)
                        agl::VertexFormatInfo::decodeVertexStreamValue(
                            &bone_weights[1],
                            static_cast<agl::VertexStreamFormat>(attribute_format[4]),
                            attribute_data[4] + attribute_stride[4] * v);

                    const sead::Vector3f pos(position.x, position.y, position.z);
                    const int influence_num = res_shape->mShapeFlags;
                    sead::Vector3f result(0.0f, 0.0f, 0.0f);
                    for (int k = 0; k < influence_num; ++k) {
                        const sead::Vector4f& indices = k < 4 ? bone_indices[0] : bone_indices[1];
                        const int mtx_index = static_cast<int>(getVectorComponent(indices, k & 3));
                        sead::Matrix34f bone_mtx;
                        getBoneWorldMatrix(&bone_mtx, mtx_to_bone[mtx_index]);
                        if (influence_num == 1) {
                            result = transformPoint(bone_mtx, pos);
                        } else {
                            if (mtx_index < smooth_mtx_num)
                                bone_mtx.setMul(bone_mtx, inv_model_mtx_array[mtx_index]);
                            const sead::Vector4f& weights =
                                k < 4 ? bone_weights[0] : bone_weights[1];
                            result +=
                                transformPoint(bone_mtx, pos) * getVectorComponent(weights, k & 3);
                        }
                    }
                    expandBounds(min, max, result);
                }
            }

            for (int k = 0; k < 5; ++k) {
                if (attribute_index[k] == -1)
                    continue;
                const u8 buffer_index =
                    shader_attribute->getAttributeBufferIndex(attribute_index[k]);
                attribute_buffer[k]->FlushMappedRange(
                    0, shader_attribute->getVertexBufferSize(buffer_index));
                attribute_buffer[k]->Unmap();
            }
        } else {
            // The bounds of the shape are the transformed bounds of every bone that it follows.
            const nn::g3d::Bounding& bounding =
                res_shape->mBoundings[res_shape->mResMesh[0].subMeshCount];
            for (int j = 0; j < res_shape->mBoundBoneNum; ++j) {
                skeleton_obj->SetShapeBoundUpdated(true);
                nn::g3d::Aabb shape_aabb;
                shape_aabb.Transform(
                    bounding,
                    reinterpret_cast<const nn::util::neon::MatrixRowMajor4x3fType&>(
                        skeleton_obj->GetWorldMtxArray()[res_shape->mBoundBoneIndices[j]]));
                expandBounds(
                    min, max,
                    sead::Vector3f(shape_aabb.mMin.x, shape_aabb.mMin.y, shape_aabb.mMin.z));
                expandBounds(
                    min, max,
                    sead::Vector3f(shape_aabb.mMax.x, shape_aabb.mMax.y, shape_aabb.mMax.z));
            }
        }

        // Merges the bounds of the shape into the box; the shape keeps the box unchanged when its
        // own bounds are empty.
        const sead::Vector3f box_min = aabb->getMin();
        const sead::Vector3f box_max = aabb->getMax();
        aabb->setMin(sead::Vector3f(sead::Mathf::min(min.x, box_min.x),
                                    sead::Mathf::min(min.y, box_min.y),
                                    sead::Mathf::min(min.z, box_min.z)));
        aabb->setMax(sead::Vector3f(sead::Mathf::max(max.x, box_max.x),
                                    sead::Mathf::max(max.y, box_max.y),
                                    sead::Mathf::max(max.z, box_max.z)));
    }
}

// NON_MATCHING: the two bound pointers are loaded in the opposite order, and the unit bound is
// written as one wide store plus a pair store instead of two word stores plus a pair store; the
// same bounds are computed and written.
void ModelNW::calcBounding_() {
    mFlags &= ~Flag_BoundsDirty;

    if (mNumVisibleRenderUnits == 0)
        return;

    nn::g3d::Sphere* bound_sphere = mModelObj.GetBoundSphere();
    const nn::g3d::SkeletonObj* skeleton = mModelObj.GetSkeleton();

    for (int i = 0; i < mNumVisibleRenderUnits; ++i) {
        const ModelRenderUnit* render_unit = mVisibleRenderUnits[i];
        nn::g3d::ShapeObj& shape = mModelObj.GetShapes()[render_unit->getShapeIndex()];

        shape.CalculateBounding(skeleton, 0);

        const nn::g3d::Sphere* shape_bound = &shape.GetBoundSphereArray()[0];
        if (i > 0)
            bound_sphere->Merge(*bound_sphere, *shape_bound);
        else
            *bound_sphere = *shape_bound;

        if (mAttributeFlags.isOn(Attribute::ShapeCulling)) {
            const int sub_mesh_num = shape.GetResShape()->mLod;
            for (int j = 0; j < sub_mesh_num; ++j)
                shape.CalculateSubMeshBounding(skeleton, j);
        }
    }

    *mUnitBoundPtr = sead::Sphere<sead::Vector3f>(sead::Vector3f(bound_sphere->mPosition.x,
                                                                 bound_sphere->mPosition.y,
                                                                 bound_sphere->mPosition.z),
                                                  bound_sphere->mRadius);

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
        return (mFlags & Flag_SkeletalAnimation) != 0;
    case BoolType::LocalMatrixUpdate:
        return (mFlags & Flag_LocalMatrixUpdate) != 0;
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
        const auto* res_model = mModelObj.GetResource();
        if (reinterpret_cast<const nn::g3d::ResModelData*>(res_model)->mEx != model)
            return;
    }

    mFlags |= Flag_Edited;

    sead::Heap* heap = agl::detail::PrivateResource::instance()->getDebugHeap();
    for (int i = 0; i < getMaterialNum(); ++i)
        setUpMaterialAndShape(i, heap);

    syncResource();

    mDisplayListDirtyMask = calcMaterialDirtyMask();

    if (mDrawArray)
        mDrawArray->reset_();
}

}  // namespace gsys
