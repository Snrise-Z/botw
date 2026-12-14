#include "gsys/gsysLightRig.h"

#include "gsys/gsysMaskedSpotLight.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysPointLight.h"
#include "gsys/gsysSpotLight.h"

namespace gsys {

template <typename T>
LightRig<T>::LightRig()
    : mAnmType(0, "AnmType", "アニメタイプ", this),
      mIntensity(1.0, "Intensity", "インテンシティ", "Min=0,Max=8", this),
      mSpecular(true, "Specular", "スペキュラ有効化", this),
      mIndvSpecCol(false, "IndvSpecCol", "スペキュラ色個別指定", this),
      mColor(sead::Color4f::cWhite, "Color", "ディフューズカラー", this),
      mColorOffset(sead::Color4f(0.0, 0.0, 0.0, 0.0), "ColorOffset", "カラーオフセット", this),
      mSpecularColor(sead::Color4f::cBlack, "SpecularColor", "スペキュラカラー", this),
      mRadius(10.0, "Radius", "半径", this),
      mRadiusOffset(1.0, "RadiusOffset", "半径オフセット", this),
      mCycleA(0.2, "CycleA", "揺らぎ周期A", this), mCycleB(0.05, "CycleB", "揺らぎ周期B", this),
      mCycleAR(0.09, "CycleAR", "揺らぎ周期A(ランダム)", this),
      mCycleBR(0.003, "CycleBR", "揺らぎ周期B(ランダム)", this),
      mDampParam(1.2, "DampParam", "減衰パラメータ", this),
      mOffset(sead::Vector3f::zero, "Offset", "オフセット", this),
      mIsOffsetWorld(false, "IsOffsetWorld", "オフセットを回転しない", this) {
    mInstances.initOffset(offsetof(LightRigObj<T>, mRigObj) + IModelRigObj::getListNodeOffset());
}

template <typename T>
void LightRig<T>::initialize(int index, sead::Heap* heap) {
    ModelRig::initialize(index, heap);
}

// NON_MATCHING: the register allocator swaps the two callee-saved registers holding the access
// key and the created rig object.
template <typename T>
void LightRig<T>::bindBone_(Model* model, const BoneAccessKey& key, const sead::SafeString& name) {
    LightRigObj<T>* obj = alloc_(model);
    if (!obj)
        return;

    obj->setEnvObjNameCopy(name);
    obj->setGroupNameCopy(getEnvObjName());
    obj->mRigObj.mModelUnitIndex = key.bone_index;
    model->pushBack(key.model_unit_index, &obj->mRigObj);
    mInstances.pushBack(obj);
}

// NON_MATCHING: the validity checks of the search result are lowered with a field extract and an
// equality compare instead of a shift and a negated mask.
template <typename T>
void LightRig<T>::bindMaterial_(Model* model, const MaterialAccessKey& key,
                                const sead::SafeString&) {
    const MaterialParamAccessKey result = model->searchMaterialParam(key, "gsys_point_light_color");
    if (!result.isValid())
        return;

    ModelUnit* unit = model->getUnits()[result.model_unit_index]->mModelUnit;
    mMaterialColor = &unit->getMaterialParamVector3f(result.material_index, result.param_index);
}

template <typename T>
void LightRig<T>::release_(Model* model, int index) {
    mMaterialColor = nullptr;
}

template class LightRig<PointLight>;
template class LightRig<SpotLight>;
template class LightRig<MaskedSpotLight>;

}  // namespace gsys
