#include "gsys/gsysLightRig.h"

#include "gsys/gsysMaskedSpotLight.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"

namespace gsys {

template <typename T>
LightRig<T>::LightRig()
    : mAnmType(0, "AnmType", "アニメタイプ", this),
      mIntensity(1.0f, "Intensity", "インテンシティ", "Min=0,Max=8", this),
      mSpecular(true, "Specular", "スペキュラ有効化", this),
      mIndvSpecCol(false, "IndvSpecCol", "スペキュラ色個別指定", this),
      mColor(sead::Color4f::cWhite, "Color", "ディフューズカラー", this),
      mColorOffset(sead::Color4f(0.0f, 0.0f, 0.0f, 0.0f), "ColorOffset", "カラーオフセット", this),
      mSpecularColor(sead::Color4f::cBlack, "SpecularColor", "スペキュラカラー", this),
      mRadius(10.0f, "Radius", "半径", this),
      mRadiusOffset(1.0f, "RadiusOffset", "半径オフセット", this),
      mCycleA(0.2f, "CycleA", "揺らぎ周期A", this), mCycleB(0.05f, "CycleB", "揺らぎ周期B", this),
      mCycleAR(0.09f, "CycleAR", "揺らぎ周期A(ランダム)", this),
      mCycleBR(0.003f, "CycleBR", "揺らぎ周期B(ランダム)", this),
      mDampParam(1.2f, "DampParam", "減衰パラメータ", this),
      mOffset(sead::Vector3f::zero, "Offset", "オフセット", this),
      mIsOffsetWorld(false, "IsOffsetWorld", "オフセットを回転しない", this),
      mPointLightColor(nullptr), _4a0(0) {
    mInstances.initOffset(LightRigObj<T>::getListNodeOffset());
}

template <typename T>
LightRig<T>::~LightRig() = default;

template <typename T>
void LightRig<T>::initialize(int x, sead::Heap* heap) {
    ModelRig::initialize(x, heap);
}

// NON_MATCHING: the allocation key and the allocated object are kept in a different pair of
// callee-saved registers; every instruction and offset is otherwise identical.
template <typename T>
void LightRig<T>::bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name) {
    LightRigObj<T>* obj = alloc_(model);
    if (!obj)
        return;

    obj->setEnvObjNameCopy(name);
    obj->setGroupNameCopy(getGroupName());
    obj->mRigObj.mBoneIndex = key.bone_index;
    model->pushBack(key.model_unit_index, &obj->mRigObj);
    mInstances.pushBack(obj);
}

// NON_MATCHING: the invalid-index checks are emitted as separate extract-and-compare sequences
// instead of the original's invert-and-test-zero form; the behaviour is identical.
template <typename T>
void LightRig<T>::bindMaterial_(Model* model, const MaterialAccessKey& key,
                                const sead::SafeString&) {
    MaterialParamAccessKey access = model->searchMaterialParam(key, "gsys_point_light_color");
    if (access.param_index == -1 || access.key.model_unit_index == -1 ||
        access.key.material_index == -1)
        return;

    ModelUnit* unit = model->getUnits()[access.key.model_unit_index]->mModelUnit;
    mPointLightColor =
        &unit->getMaterialParamVector3f(access.key.material_index, access.param_index);
}

template <typename T>
void LightRig<T>::release_(Model* model, int index) {
    mPointLightColor = nullptr;
}

template <typename T>
void LightRig<T>::updateObj_(T* obj, const sead::Matrix34f& mtx, const sead::Color4f& diffuse,
                             const sead::Color4f& specular, const sead::Vector3f& dir, f32 param1,
                             f32 param2) const {}

template class LightRig<MaskedSpotLight>;

}  // namespace gsys
