#include <gsys/gsysOfxRig.h>

#include <cstddef>
#include <heap/seadHeap.h>

#include "KingSystem/Graphics/aglFxOfxBase.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysOfxLensFlareRig.h"

namespace gsys {

template <typename Impl>
OfxRig<Impl>::OfxRig()
    : ModelRig(), mPresetIndex(-1, "PresetIdx", "プリセット番号", this),
      mOffset(sead::Vector3f::zero, "Offset", "オフセット", this),
      mDirection(sead::Vector3f::ez, "Direction", "向き", this), _2e8(nullptr) {}

template <typename Impl>
OfxRig<Impl>::~OfxRig() {}

template <typename Impl>
void OfxRig<Impl>::initialize(int index, sead::Heap* heap) {
    ModelRig::initialize(index, heap);
    mHookList.initOffset(offsetof(OfxHook, mBindNode));
}

template <typename Impl>
void OfxRig<Impl>::update() {
    for (OfxHook& hook : mHookList) {
        if (hook.mObj == nullptr)
            continue;

        ModelUnit* unit = hook.mModel->getUnits()[hook.mModelUnitIndex]->mModelUnit;
        sead::Matrix34f mtx;
        unit->safeGetBoneWorldMatrix(&mtx, hook.mBoneIndex);

        sead::Vector3f offset;
        offset.setMul(mtx, mOffset.ref());
        sead::Vector3f direction = mDirection.ref();
        direction.rotate(mtx);

        updateObj_(hook.mObj, mtx, offset, direction);
    }
}

template <typename Impl>
void OfxRig<Impl>::drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                             const sead::Matrix44f& mtx2, int index) const {
    for (OfxHook& hook : mHookList) {
        if (hook.mObj == nullptr)
            continue;

        reinterpret_cast<agl::fx::OfxBase*>(hook.mObj->mOfx)->requestDebugDraw();
        reinterpret_cast<agl::fx::OfxBase*>(hook.mObj->mOfx)->drawDebugOfx(context, index);
    }
}

template <typename Impl>
void OfxRig<Impl>::bindBone_(Model*, const BoneAccessKey&, const sead::SafeString&) {}

template <typename Impl>
void OfxRig<Impl>::bindMaterial_(Model*, const MaterialAccessKey&, const sead::SafeString&) {}

template <typename Impl>
void OfxRig<Impl>::release_(Model*, int) {}

template class OfxRig<OfxLargeLensFlareImpl>;

}  // namespace gsys
