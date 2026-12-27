#include "gsys/gsysModel.h"

#include <detail/aglPrivateResource.h>
#include <g3d/aglMaterialObj.h>
#include <heap/seadHeapMgr.h>
#include <math/seadMathCalcCommon.h>
#include <nn/g3d/g3d_MaterialObj.h>
#include <nn/g3d/g3d_ResMaterial.h>
#include <prim/seadBitUtil.h>
#include <prim/seadScopedLock.h>
#include "gsys/gsysG3dResModelEx.h"
#include "gsys/gsysIModelRigObj.h"
#include "gsys/gsysMemAllocator.h"
#include "gsys/gsysModelDebugInfo.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelResource.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelViewLodData.h"
#include "gsys/gsysORUtil.h"

namespace gsys {

Model::CreateArg::CreateArg()
    : mModelUnitNum(0x40), mNumViews(1), mRegisterOR(true), mCreateLocalLightMap(true),
      mCreateDynamicEnvInfo(true), mAssignXluZPrePassID(true), mUserData(0) {}

Model* Model::postCreateModel_(Model* model, ModelResource*, sead::Heap*, bool success) {
    if (model && !success) {
        destroy(model);
        return nullptr;
    }
    return model;
}

Model* Model::create_(const sead::SafeString& name, const CreateArg& arg, sead::Heap* heap) {
    MemAllocator allocator(heap ? heap : sead::HeapMgr::instance()->getCurrentHeap());
    void* memory = allocator.tryAlloc(sizeof(Model), alignof(Model));
    if (!memory)
        return nullptr;

    auto* model = new (memory) Model;
    model->mUserData = arg.mUserData;
    model->mFlags.change(CreateLocalLightMap, arg.mCreateLocalLightMap);
    model->mFlags.change(CreateDynamicEnvInfo, arg.mCreateDynamicEnvInfo);
    model->mFlags.change(AssignXluZPrePassID, arg.mAssignXluZPrePassID);

    model->initialize_(arg.mModelUnitNum, arg.mNumViews, heap);
    model->mName.copy(name);
    ModelMgr::instance()->add_(model, arg.mRegisterOR, heap);
    return model;
}

bool Model::initialize_(int unit_num, int view_num, sead::Heap* heap) {
    mUnitPool.tryAllocBuffer(unit_num, heap);
    mUnitAccess.allocBuffer(unit_num, heap, 8);
    mUnitTree.allocBuffer(unit_num, heap, 8);
    mNumViews = u8(view_num);
    ORUtil::setNodeMeta(this, ORUtil::Category::Model, ORUtil::Attribute::Debug,
                        agl::detail::PrivateResource::instance()->getDebugHeap());
    return true;
}

// NON_MATCHING: the loop tests the unit result before the count rather than after it, and the
// compiler explicitly passes null for the unused last argument of the out-of-line createModelUnit_.
Model* Model::create(ModelResource* resource, const sead::SafeString& name, const CreateArg& arg,
                     sead::Heap* heap, const FFLResource*) {
    auto* model = create_(name, arg, heap);
    if (!model)
        return nullptr;

    model->mResource = resource;
    const int count = resource->getModelCount();
    for (int i = 0; i < count; ++i) {
        const auto* res_model = resource->getG3dResModelEx(i);
        if (!createModelUnit_(model, resource, res_model->getName(), heap, nullptr))
            break;
    }
    return model;
}

// NON_MATCHING: createModelUnit_ is only declared here, so the compiler passes the unused null
// argument explicitly and assigns the model, resource and name pointers to different registers.
Model* Model::create(ModelResource* resource, const char** names, u32 num_names,
                     const sead::SafeString& name, const CreateArg& arg, sead::Heap* heap,
                     const FFLResource*) {
    auto* model = create_(name, arg, heap);
    if (!model)
        return nullptr;

    // Unlike the whole-resource overload, an absent unit does not skip later requested names.
    for (u32 i = 0; i < num_names; ++i)
        createModelUnit_(model, resource, names[i], heap, nullptr);
    return model;
}

void Model::destroy(Model* model) {
    delete model;
}

void Model::bind(ModelScene* scene) {
    if (mScene && mScene != scene)
        mScene->unbind_(this);
    mScene = scene;
    bindToModelScene();
}

void Model::clearModelAccesssHandle() {
    auto lock = sead::makeScopedLock(mCS);
    for (auto it = mHandleList.robustBegin(); it != mHandleList.robustEnd(); ++it)
        it->remove();
}

bool Model::isBounded(int model_unit_index, IModelRigObj* rig) const {
    return mUnitAccess.unsafeAt(model_unit_index)->mRigObjects.indexOf(rig) != -1;
}

void Model::pushBack(int model_unit_index, IModelRigObj* rig) {
    mUnitAccess[model_unit_index]->mRigObjects.pushBack(rig);
}

bool Model::erase(int model_unit_index, IModelRigObj* rig) {
    mUnitAccess[model_unit_index]->mRigObjects.erase(rig);
    return true;
}

ModelUnit* Model::pushBack(ModelUnit* unit, bool take_ownership, sead::Heap* heap) {
    addModelUnit_(unit, take_ownership, heap);
    return unit;
}

void Model::clear() {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it) {
        it->mModelUnit->unbindResource();
        it->mRigObjects.clear();
    }
    mNumModels = 0;
    mUnitAccess.clear();
    mUnitTree.clear();
    if (mFlags.isOff(FixedCalcWeight))
        mCalcWeight = 0;
    if (mDebugInfo)
        mDebugInfo->resetEditModelIndex();
}

// NON_MATCHING: the compiler keeps the parent ModelInfo pointer rather than advancing it to
// mParentBone; it reads both indices at the same addresses and preserves the level order.
void Model::updateTree_() {
    // Keep access order within each level, but always update a parent before its children.
    mUnitTree.clear();
    for (int level = 0; mUnitAccess.size() != mUnitTree.size(); ++level) {
        for (auto& info : mUnitAccess) {
            int depth = 0;
            const BoneAccessKey* parent = &info.mParentBone;
            while (parent->isValid()) {
                parent = &mUnitAccess[parent->model_unit_index]->mParentBone;
                ++depth;
            }
            if (depth == level)
                mUnitTree.pushBack(&info);
        }
    }
}

// NON_MATCHING: the compiler pairs different adjacent stores when initializing the three counts
// and four buffer descriptors. The resulting builder fields and cache flags are identical.
ModelAnimation* Model::createAnimation(ModelResource** resource, s32 num,
                                       const ModelAnimation::CreateArg& arg, sead::Heap* heap) {
    auto* debug_heap = agl::detail::PrivateResource::instance()->getDebugHeap();
    ModelAnimation::CreateResult result;
    result.mModelBoneCount = -1;
    result.mBoneCount = -1;
    result.mFrameCount = -1;
    result.mEnableFrameCache = 1;
    result.mUseFrameCache = 0;
    result.mEnableBoneBuffer = 0;
    mAnimation =
        ModelAnimation::create(resource, nullptr, num, arg, this, &result, heap, debug_heap);
    if (debug_heap && mDebugInfo)
        mDebugInfo->initializeAnimation(result, debug_heap);
    return mAnimation;
}

void Model::destroyAnimation() {
    if (mAnimation) {
        mAnimation->finalize();
        ModelAnimation::destroy(mAnimation);
        mAnimation = nullptr;
    }
}

ModelUnitGroup* Model::createUnitGroup(const ModelUnitGroup::CreateArg& arg, sead::Heap* heap) {
    MemAllocator allocator(heap ? heap : sead::HeapMgr::instance()->getCurrentHeap());
    void* memory = allocator.tryAlloc(sizeof(ModelUnitGroup), alignof(ModelUnitGroup));
    if (!memory)
        return nullptr;

    auto* debug_heap = agl::detail::PrivateResource::instance()->getDebugHeap();
    auto* group = new (memory) ModelUnitGroup(arg, this, heap, debug_heap);
    // Each removal changes the access indices of the units still in the table.
    for (int i = 0; i < group->mUnits.size(); ++i) {
        mUnitAccess.erase(group->mUnits.unsafeAt(i)->mAccessIndex, 1);
        int index = 0;
        for (auto& info : mUnitAccess)
            info.mAccessIndex = u16(index++);
    }

    // All alternatives share a single entry, initially occupied by the first one.
    for (int i = 0; i < group->mUnits.size(); ++i)
        group->mUnits.unsafeAt(i)->mAccessIndex = u16(mUnitAccess.size());
    mUnitAccess.pushBack(group->mUnits[0]);

    // The inactive alternatives of older groups were not in the table during renumbering.
    ModelUnitGroup** next = &mUnitGroups;
    while (auto* current = *next) {
        auto& units = current->mUnits;
        for (int i = 1; i < units.size(); ++i)
            units.unsafeAt(i)->mAccessIndex -= group->mUnits.size();
        next = &current->mNext;
    }
    *next = group;
    return group;
}

void Model::edit_(const G3dResModelEx* model) {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it) {
        if (auto* unit = sead::DynamicCast<ModelNW>(it->mModelUnit))
            unit->edit(model);
    }
    if (mAnimation) {
        mAnimation->forceRebindSkeletalAnm();
        mAnimation->forceRebindMaterialAnm();
    }
}

void Model::updateModelAccesssHandle_() {
    auto lock = sead::makeScopedLock(mCS);
    for (auto& handle : mHandleList)
        handle.search();
}

void Model::add_(IModelAccesssHandle* handle) const {
    auto lock = sead::makeScopedLock(mCS);
    mHandleList.pushBack(handle);
}

void Model::remove_(IModelAccesssHandle* handle) const {
    auto lock = sead::makeScopedLock(mCS);
    mHandleList.erase(handle);
}

void Model::bindToModelScene() {
    if (!mScene)
        return;

    mScene->bind_(this);
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        it->mModelUnit->bind(mScene);
}

s32 Model::searchModelUnitIndex_(const sead::SafeString& name) const {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it) {
        if (name == it->mModelUnit->getName())
            return it.getIndex();
    }
    return -1;
}

u32 Model::countBoneNum() const {
    u32 count = 0;
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        count += it->mModelUnit->getBoneNum();
    return count;
}

u32 Model::countBoneMax() const {
    int count = 0;
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        count = sead::Mathi::max(count, it->mModelUnit->getBoneNum());
    return count;
}

u32 Model::getMaterialNum() const {
    u32 count = 0;
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        count += it->mModelUnit->getMaterialNum();
    return count;
}

u32 Model::countMaterialMax() const {
    int count = 0;
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        count = sead::Mathi::max(count, it->mModelUnit->getMaterialNum());
    return count;
}

void Model::setCalcWeight(u32 weight, bool use_fixed_weight) {
    mFlags.change(FixedCalcWeight, use_fixed_weight);
    if (!use_fixed_weight)
        weight = countBoneNum();
    mCalcWeight = weight;
}

int Model::searchBone(const sead::SafeString& bone_name) const {
    BoneAccessKey key;
    int index = 0;
    for (const auto& info : mUnitAccess) {
        const int bone = info.mModelUnit->searchBoneIndex(bone_name);
        if (bone != -1) {
            key.model_unit_index = s16(index);
            key.bone_index = s16(bone);
            break;
        }
        ++index;
    }
    return sead::BitUtil::bitCast<int>(key);
}

void Model::setBoneLocalMatrix(const BoneAccessKey& key, const sead::Matrix34f& matrix,
                               const sead::Vector3f& scale) {
    auto* unit = mUnitAccess.unsafeAt(key.model_unit_index)->mModelUnit;
    unit->setBoneLocalMatrix(matrix, scale, key.bone_index);
}

void Model::setBoneLocalRTMatrix(const BoneAccessKey& key, const sead::Matrix34f& matrix) {
    auto* unit = mUnitAccess.unsafeAt(key.model_unit_index)->mModelUnit;
    unit->setBoneLocalRTMatrix(matrix, key.bone_index);
}

void Model::setBoneWorldMatrix(const BoneAccessKey& key, const sead::Matrix34f& matrix) {
    auto* unit = mUnitAccess.unsafeAt(key.model_unit_index)->mModelUnit;
    unit->setBoneWorldMatrix(matrix, key.bone_index);
}

void Model::clearBoneLocalMatrix() const {
    for (const auto& info : mUnitAccess)
        info.mModelUnit->clearBoneLocalMatrix();
}

void Model::setVisible(bool visible, s32 mask_index) {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        it->mModelUnit->mVisibilityMask.changeBit(mask_index, visible);
}

bool Model::isVisible(s32 mask_index) const {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it) {
        if (it->mModelUnit->mVisibilityMask.isOnBit(mask_index))
            return true;
    }
    return false;
}

void Model::setVisibleDirect(u32 mask) {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        it->mModelUnit->mVisibilityMask.setDirect(u16(mask));
}

u32 Model::getVisibleDirect() const {
    u32 mask = 0;
    for (const auto& info : mUnitAccess)
        mask |= info.mModelUnit->getVisibilityMask();
    return mask;
}

u32 Model::getRenderedFlag() const {
    u32 flags = 0;
    for (const auto& info : mUnitAccess)
        flags |= info.mModelUnit->mCullResult;
    return flags;
}

s32 Model::getMaxRenderingGeneration() const {
    u32 generation = 0;
    for (const auto& info : mUnitAccess)
        generation = sead::MathCalcCommon<u32>::max(generation, info.mModelUnit->mFrame);
    return s32(generation);
}

f32 Model::getMaxViewDepth(int view_index) const {
    // The original starts with the largest positive float even for a non-empty model.
    f32 depth = sead::Mathf::maxNumber();
    for (const auto& info : mUnitAccess) {
        const f32 view_depth = info.mModelUnit->mViewData[view_index].mViewInfo.mValue2;
        if (view_depth > depth)
            depth = view_depth;
    }
    return depth;
}

namespace {
ModelAutoAnimation* getAutoAnimation(const ModelInfo& info) {
    auto* unit = sead::DynamicCast<ModelNW>(info.mModelUnit);
    return unit ? unit->getAutoAnimation() : nullptr;
}
}  // namespace

void Model::setAutoAnimationFrameRate(f32 rate) {
    mAutoAnimationFrameRate = rate;
    for (const auto& info : mUnitAccess) {
        if (auto* animation = getAutoAnimation(info))
            animation->setSpeed(rate);
    }
}

void Model::forceAutoAnimationFrame(f32 frame) {
    for (const auto& info : mUnitAccess) {
        if (auto* animation = getAutoAnimation(info))
            animation->forceFrame(frame);
    }
}

void Model::forceUpdateAutoAnimation() {
    for (const auto& info : mUnitAccess) {
        if (auto* animation = getAutoAnimation(info))
            animation->forceUpdate();
    }
}

MaterialAccessKey Model::searchMaterial(const sead::SafeString& material_name) const {
    MaterialAccessKey key;
    int index = 0;
    for (const auto& info : mUnitAccess) {
        const int material = info.mModelUnit->searchMaterialIndex(material_name);
        if (material != -1) {
            key.model_unit_index = s16(index);
            key.material_index = s16(material);
            break;
        }
        ++index;
    }
    return key;
}

void Model::setMaterialVisibleAll(bool visible) {
    for (const auto& info : mUnitAccess)
        info.mModelUnit->setMaterialVisibleAll(visible);
}

// NON_MATCHING: the material index is sign-extended directly into the argument register and the
// low 16 bits of the parameter index are inserted into the result without an extra mask.
MaterialParamAccessKey Model::searchMaterialParam(const MaterialAccessKey& key,
                                                  const sead::SafeString& param_name) const {
    MaterialParamAccessKey param;
    param.model_unit_index = key.model_unit_index;
    param.material_index = key.material_index;
    const auto* unit = mUnitAccess.unsafeAt(key.model_unit_index)->mModelUnit;
    param.param_index = s16(unit->searchMaterialParamIndex(key.material_index, param_name));
    return param;
}

s32 Model::searchModelUnitAccessIndex(const sead::SafeString& name) const {
    int index = 0;
    for (const auto& info : mUnitAccess) {
        if (name == info.mModelUnit->getName())
            return index;
        ++index;
    }
    return -1;
}

inline bool Model::canBindToBone_(const ModelInfo& info, const BoneAccessKey& key) const {
    // An invalid key removes the binding.
    if (!key.isValid())
        return true;
    if (&info == mUnitAccess[key.model_unit_index])
        return false;

    // An existing parent chain must end within the number of units in the pool.
    const auto* link = &key;
    int depth = 0;
    while (link->isValid()) {
        const auto* parent = mUnitAccess[link->model_unit_index];
        if (depth == mNumModels)
            return false;
        link = &parent->mParentBone;
        ++depth;
    }
    return true;
}

// NON_MATCHING: the packed key is read once and the ancestor walk counts down instead of up.
// The same self and depth checks clear rejected bindings before the inlined tree rebuild.
bool Model::bindModelToBone(ModelUnit* unit, const int* bone_index, bool ignore_scale) {
    for (int i = 0; i < mNumModels; ++i) {
        auto& info = mUnitPool[i];
        if (info.mModelUnit != unit)
            continue;

        if (ignore_scale)
            info.mFlags |= ModelInfo::IgnoreParentScale;
        else
            info.mFlags &= ~ModelInfo::IgnoreParentScale;

        const auto key = sead::BitUtil::bitCast<BoneAccessKey>(*bone_index);
        const bool valid = canBindToBone_(info, key);
        if (valid)
            info.mParentBone = key;
        else
            info.mParentBone.reset();
        updateTree_();
        return valid;
    }
    return false;
}

void Model::clearMaterialTexture() {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it) {
        const int count = it->mModelUnit->getMaterialNum();
        for (int i = 0; i < count; ++i)
            it->mModelUnit->clearTexture(i);
    }
    if (mAnimation)
        mAnimation->forceRebindMaterialAnm();
}

void Model::replaceTexture(const nn::gfx::ResTexture* texture, const sead::SafeString& name,
                           const MaterialAccessKey& key) {
    auto* unit = sead::DynamicCast<ModelNW>(mUnitAccess.unsafeAt(key.model_unit_index)->mModelUnit);
    if (!unit)
        return;

    auto* material = &unit->getModelObj()->GetMaterials()[key.material_index];
    for (int i = 0; i < material->GetResMaterial()->mTextureCount; ++i) {
        if (name == agl::g3d::MaterialObj::GetResTextureName(material, i))
            agl::g3d::MaterialObj::SetResTexture(material, i,
                                                 const_cast<nn::gfx::ResTexture*>(texture));
    }
}

void Model::replaceTexture(const nn::gfx::ResTexture* texture, const sead::SafeString& name) {
    int index = 0;
    for (const auto& info : mUnitAccess) {
        const int count = info.mModelUnit->getMaterialNum();
        for (int i = 0; i < count; ++i) {
            MaterialAccessKey key;
            key.model_unit_index = s16(index);
            key.material_index = s16(i);
            replaceTexture(texture, name, key);
        }
        ++index;
    }
}

void Model::resetRenderOption(ModelEnum::RenderOption option) {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        it->mModelUnit->resetRenderOption(option);
}

void Model::resetRenderViewOption(ModelEnum::RenderViewOption option, int) {
    // The model-level reset always applies to every view, regardless of the requested index.
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        it->mModelUnit->resetRenderViewOption(option, -1);
}

void Model::setXluZPrePassID(u32 id) {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        it->mModelUnit->setXluZPrePassID(s32(id));
}

void Model::setEnableRenderToDepthShadow(bool enabled, s32 view_index) {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        it->mModelUnit->enableRenderViewOption(ModelEnum::RenderViewOption::RenderToDepthShadow,
                                               enabled, view_index);
}

void Model::setEnableRenderToDepthShadowOnly(bool enabled, s32 view_index) {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        it->mModelUnit->enableRenderViewOption(ModelEnum::RenderViewOption::RenderToDepthShadowOnly,
                                               enabled, view_index);
}

void Model::setEnableToolRendering(bool enabled) {
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it)
        it->mModelUnit->enableRenderOption(ModelEnum::RenderOption::ToolRendering, enabled);
}

void Model::mergeLodLevel(int unit_index) {
    auto& reference = mUnitPool[unit_index];
    reference.mFlags &= ~ModelInfo::ReferenceLod;
    reference.mNextLod = nullptr;
    reference.mModelUnit->setReferenceLod(*reference.mModelUnit);

    auto* last = &reference;
    const auto end = mUnitPool.begin(mNumModels);
    for (auto it = mUnitPool.begin(); it != end; ++it) {
        if (&*it == &reference)
            continue;
        it->mFlags |= ModelInfo::ReferenceLod;
        it->mNextLod = nullptr;
        it->mModelUnit->setReferenceLod(*reference.mModelUnit);
        last->mNextLod = &*it;
        last = &*it;
    }
}

void Model::updateWorldMatrix(int tree_index) {
    updateWorldMatrixModelUnit_(mUnitTree[tree_index]);
}

// NON_MATCHING: the compiler keeps the basis vectors in floating-point registers and spills a
// different component across the square root calls. All three normalizations use the same order.
int Model::updateWorldMatrixModelUnit_(ModelInfo* info) {
    if (mUnitAccess.unsafeAt(info->mAccessIndex)->mFlags & ModelInfo::UpdateWorldMatrix) {
        auto* unit = info->mModelUnit;
        const auto& key = info->mParentBone;
        if (key.isValid()) {
            auto* parent = mUnitAccess.unsafeAt(key.model_unit_index)->mModelUnit;
            if (parent->check(ModelUnit::BoolType::LocalMatrixUpdate) ||
                unit->check(ModelUnit::BoolType::SkeletalAnimation)) {
                sead::Matrix34f matrix;
                parent->getBoneWorldMatrix(&matrix, key.bone_index);
                if (info->mFlags & ModelInfo::IgnoreParentScale) {
                    auto x = matrix.getBase(0);
                    auto y = matrix.getBase(1);
                    auto z = matrix.getBase(2);
                    x.normalize();
                    y.normalize();
                    z.normalize();
                    matrix.setBase(0, x);
                    matrix.setBase(1, y);
                    matrix.setBase(2, z);
                }
                unit->calcWorld(matrix, sead::Vector3f::ones);
            }
        } else if (mFlags.isOn(Dirty) || unit->check(ModelUnit::BoolType::SkeletalAnimation)) {
            const sead::Vector3f scale(mScale.x * mScaleMultiplier.x, mScale.y * mScaleMultiplier.y,
                                       mScale.z * mScaleMultiplier.z);
            unit->calcWorld(mMatrix, scale);
        }
    }
    return info->mAccessIndex;
}

void Model::updateBounding() {
    for (auto& info : mUnitTree)
        info.mModelUnit->calcBounding();
}

// NON_MATCHING: only the destination register of the final radius multiplication differs.
void Model::gatherBounding_() const {
    sead::Sphere<sead::Vector3f>* result = nullptr;
    for (const auto& info : mUnitTree) {
        const auto* unit = info.mModelUnit;
        if (!unit->getVisibilityMask())
            continue;
        const auto& bound = *unit->mUnitBoundPtr;
        if (!result) {
            mBoundSphere = bound;
            result = &mBoundSphere;
            continue;
        }

        auto direction = result->mCenter - bound.mCenter;
        const f32 distance = direction.normalize();
        const f32 difference = result->mRadius - bound.mRadius;
        if (distance < sead::Mathf::abs(difference)) {
            // One sphere encloses the other.
            if (difference < 0.0f)
                *result = bound;
        } else {
            const auto first = direction * result->mRadius + result->mCenter;
            const auto second = bound.mCenter - direction * bound.mRadius;
            result->mCenter = (first + second) * 0.5f;
            result->mRadius = (distance + result->mRadius + bound.mRadius) * 0.5f;
        }
    }
}

void Model::getBoundSphere(sead::Sphere<sead::Vector3f>* sphere) const {
    const auto* bound = mBoundSphereOverride;
    if (!bound) {
        gatherBounding_();
        bound = &mBoundSphere;
    }
    *sphere = *bound;
}

void Model::calcBoundAABB(sead::BoundBox3f* aabb, bool calc_skinned) const {
    aabb->setUndef();
    for (const auto& info : mUnitTree) {
        if (!info.mModelUnit->getVisibilityMask())
            continue;
        auto* unit = sead::DynamicCast<ModelNW>(info.mModelUnit);
        if (!unit)
            continue;
        sead::BoundBox3f box;
        unit->calcBoundAABB(&box, calc_skinned);
        if (aabb->mMin.x > box.mMin.x)
            aabb->mMin.x = box.mMin.x;
        if (aabb->mMin.y > box.mMin.y)
            aabb->mMin.y = box.mMin.y;
        if (aabb->mMin.z > box.mMin.z)
            aabb->mMin.z = box.mMin.z;
        if (aabb->mMax.x < box.mMax.x)
            aabb->mMax.x = box.mMax.x;
        if (aabb->mMax.y < box.mMax.y)
            aabb->mMax.y = box.mMax.y;
        if (aabb->mMax.z < box.mMax.z)
            aabb->mMax.z = box.mMax.z;
    }
}

void Model::requestUpdate(u32 flag) {
    mUpdateFlags = u8(flag);
    mRequestFlags.set(Update);
}

bool Model::updateRequestDraw_() {
    if (mRequestFlags.isOn(InUse) || mFlags.isOn(DeleteRequested)) {
        mRequestFlags.reset(Draw | Update);
        return false;
    }
    mRequestFlags.reset(Draw);
    if (mRequestFlags.isOn(Update)) {
        updateFromRequest_();
        mRequestFlags.reset(Update);
    }
    mRequestFlags.set(DrawAccepted);
    return true;
}

void Model::requestDraw() {
    if (mRequestFlags.isOff(InUse | Draw) && mScene->isPrepared()) {
        mScene->mJobQueue.mRequestModels.pushBack(this);
        mRequestFlags.set(Draw);
    }
}

void Model::setDebugTag(const sead::SafeString& tag) {
    for (auto& info : mUnitAccess)
        info.mModelUnit->setDebugTag(tag);
}

}  // namespace gsys
