#include "gsys/gsysMaskedSpotLightRig.h"

#include <utility/aglDevTools.h>

#include "gsys/gsysModel.h"
#include "gsys/gsysModelScene.h"

namespace agl::env {

template EnvObj* EnvObj::TypeToID<gsys::MaskedSpotLightRig>::createInstance(sead::Heap*);

}  // namespace agl::env

namespace gsys {

// NON_MATCHING: the original stores the direction parameter's vtable pointer twice because it
// references both the agl library's and the module-local copy of the same template instantiation;
// our build resolves them to a single vtable and therefore does not emit the redundant store. All
// values, sizes and the control flow are otherwise identical.
MaskedSpotLightRig::MaskedSpotLightRig()
    : mDirection(sead::Vector3f::zero, "Direction", "方向", this),
      mIsFollowDir(true, "IsFollowDir", "向きを追従", this),
      mAngle(0.8, "Angle", "開き角度", "Min=0.01, Max=3.14", this),
      mAngleDamp(1.0, "AngleDamp", "角度減衰", "Min=0, Max=5", this), mIsEnableShadow(false) {}

MaskedSpotLightRig::~MaskedSpotLightRig() = default;

LightRigObj<MaskedSpotLight>* MaskedSpotLightRig::alloc_(Model* model) {
    LightRigObj<MaskedSpotLight>* obj = model->getScene()->getGI().alloc(this);
    if (obj)
        obj->mIsEnableShadow.ref() = false;
    return obj;
}

void MaskedSpotLightRig::release_(Model* model, int index) {
    model->getScene()->getGI().free(this, model, index);
    mMaterialColor = nullptr;
}

void MaskedSpotLightRig::updateObj_(MaskedSpotLight* obj, const sead::Matrix34f& mtx,
                                    const sead::Color4f& diffuse, const sead::Color4f& specular,
                                    const sead::Vector3f& position, f32 length,
                                    f32 damp_scale) const {
    sead::Vector3f direction = mDirection.ref();
    if (mIsFollowDir.ref())
        direction.setRotated(mtx, mDirection.ref());

    obj->mDiffuseColor.ref() = diffuse;
    obj->mSpecularColor.ref() = specular;
    obj->mPosition.ref() = position;
    obj->mDirection.ref() = direction;
    obj->mLength.ref() = length;
    obj->mAngle.ref() = mAngle.ref() * 0.5f;
    obj->mIntensity.ref() = mIntensity.ref();
    obj->mDistDamp.ref() = mDampParam.ref();
    const f32 angle_damp = mAngleDamp.ref() * damp_scale;
    obj->mAngleDamp.ref() = angle_damp;

    if (mIsEnableShadow)
        obj->mIsEnableShadow.ref() = true;
}

void MaskedSpotLightRig::drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                                   const sead::Matrix44f& mtx2, int) const {
    for (LightRigObj<MaskedSpotLight>& obj : mInstances) {
        agl::utl::DevTools::drawSpotLight(context, obj.mPosition.ref(), obj.mDirection.ref(),
                                          obj.mDiffuseColor.ref(), obj.mAngle.ref(),
                                          obj.mLength.ref(), mtx, mtx2);
    }
}

s32 MaskedSpotLightRig::getTypeID() const {
    return sTypeInfo->id;
}

}  // namespace gsys
