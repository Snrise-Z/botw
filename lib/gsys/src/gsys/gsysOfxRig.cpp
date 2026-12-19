#include "gsys/gsysOfxRig.h"

#include <cstddef>

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>

#include "KingSystem/Graphics/aglFxOfxBase.h"
#include "gsys/gsysOfxLargeLensFlareImpl.h"
#include "gsys/gsysOfxLensFlareImpl.h"
#include "gsys/gsysOfxLensFlareRig.h"

namespace gsys {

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

        reinterpret_cast<agl::fx::OfxBase*>(hook->mObj->mOfx)->mDrawFlags |= 0x80;
        reinterpret_cast<agl::fx::OfxBase*>(hook->mObj->mOfx)->drawDebugOfx(context, index);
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

}  // namespace gsys
