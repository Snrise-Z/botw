#include "gsys/gsysOfxRig.h"

#include <cstddef>

#include "gsys/gsysModel.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysOfxLargeLensFlareRig.h"
#include "gsys/gsysOfxLensFlareRig.h"

namespace gsys {

template <typename Impl>
void OfxRig<Impl>::OfxHook::bind(OfxRig* rig, Model* model, const BoneAccessKey& key) {
    mState = -1;
    mPrevState = 0;
    mRig = rig;
    mObj = nullptr;
    mModel = model;
    mKey = key;
    rig->mHooks.pushBack(this);
    model->pushBack(key.model_unit_index, this);
}

// NON_MATCHING: the compiler folds the 16-bit mask and the nonzero test into one operation
// because getVisibilityMask already returns a zero-extended u16.
template <typename Impl>
void OfxRig<Impl>::OfxHook::updateFromModel(ModelUnit* unit, u32 flags, f32) {
    const u16 visible_views = unit->getVisibilityMask() & flags;
    mState = visible_views != 0;
}

template <typename Impl>
OfxRig<Impl>::OfxRig()
    : mPresetIndex(-1, "PresetIdx", "プリセット番号", this),
      mOffset(sead::Vector3f::zero, "Offset", "オフセット", this),
      mDirection(sead::Vector3f::ez, "Direction", "向き", this) {}

template <typename Impl>
OfxRig<Impl>::~OfxRig() = default;

template <typename Impl>
void OfxRig<Impl>::initialize(int x, sead::Heap* heap) {
    ModelRig::initialize(x, heap);
    mHooks.initOffset(offsetof(OfxHook, mBindNode));
}

template <typename Impl>
void OfxRig<Impl>::update() {
    for (auto it = mHooks.begin(), end = mHooks.end(); it != end; ++it) {
        OfxHook* hook = &*it;
        if (!hook->mObj)
            continue;

        sead::Matrix34f mtx;
        ModelUnit* unit = hook->mModel->getUnits()[hook->mKey.model_unit_index]->mModelUnit;
        unit->safeGetBoneWorldMatrix(&mtx, hook->mKey.bone_index);

        sead::Vector3f position;
        position.setMul(mtx, mOffset.ref());
        sead::Vector3f direction = mDirection.ref();
        direction.rotate(mtx);

        updateObj_(hook->mObj, mtx, position, direction);
    }
}

template <typename Impl>
void OfxRig<Impl>::drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                             const sead::Matrix44f& mtx2, s32 index) const {
    for (auto it = mHooks.begin(), end = mHooks.end(); it != end; ++it) {
        OfxHook* hook = &*it;
        if (!hook->mObj)
            continue;

        hook->mObj->mOfx->mDrawFlags |= 0x80;
        hook->mObj->mOfx->drawDebugOfx(context, index);
    }
}

template <typename Impl>
void OfxRig<Impl>::bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name) {
}

template <typename Impl>
void OfxRig<Impl>::bindMaterial_(Model* model, const MaterialAccessKey& key,
                                 const sead::SafeString& name) {}

template <typename Impl>
void OfxRig<Impl>::release_(Model* model, int index) {}

template class OfxRig<OfxLensFlareImpl>;
template class OfxRig<OfxLargeLensFlareImpl>;

OfxLensFlareRig::~OfxLensFlareRig() = default;

void OfxLensFlareRig::drawDebug(agl::DrawContext* context, const sead::Matrix34f& view,
                                const sead::Matrix44f& projection, s32 index) const {
    OfxRig::drawDebug(context, view, projection, index);
}

s32 OfxLensFlareRig::getTypeID() const {
    return sTypeInfo->id;
}

void OfxLensFlareRig::bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString&) {
    auto* hook = model->getScene()->getFx().getOfxLensFlareResMgr().allocHook();
    hook->bind(this, model, key);
}

void OfxLensFlareRig::release_(Model* model, int index) {
    model->getScene()->getFx().getOfxLensFlareResMgr().release(this, model, index);
}

void OfxLensFlareRig::updateObj_(OfxObj* obj, const sead::Matrix34f& mtx,
                                 const sead::Vector3f& position,
                                 const sead::Vector3f& direction) const {
    obj->mOfx->getPreset()->setPosition(position);
    obj->mOfx->getPreset()->setDirection(direction);
}

OfxLargeLensFlareRig::~OfxLargeLensFlareRig() = default;

void OfxLargeLensFlareRig::drawDebug(agl::DrawContext* context, const sead::Matrix34f& view,
                                     const sead::Matrix44f& projection, s32 index) const {
    OfxRig::drawDebug(context, view, projection, index);
}

s32 OfxLargeLensFlareRig::getTypeID() const {
    return sTypeInfo->id;
}

void OfxLargeLensFlareRig::bindBone_(Model* model, const BoneAccessKey& key,
                                     const sead::SafeString&) {
    auto* hook = model->getScene()->getFx().getOfxLargeLensFlareResMgr().allocHook();
    hook->bind(this, model, key);
}

void OfxLargeLensFlareRig::release_(Model* model, int index) {
    model->getScene()->getFx().getOfxLargeLensFlareResMgr().release(this, model, index);
}

void OfxLargeLensFlareRig::updateObj_(OfxObj* obj, const sead::Matrix34f& mtx,
                                      const sead::Vector3f& position,
                                      const sead::Vector3f& direction) const {
    obj->mOfx->getPreset()->setPosition(position);
    obj->mOfx->getPreset()->setDirection(direction);
}

}  // namespace gsys
