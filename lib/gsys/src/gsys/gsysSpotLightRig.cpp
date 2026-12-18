#include "gsys/gsysSpotLightRig.h"

#include <utility/aglDevTools.h>

#include "gsys/gsysModel.h"
#include "gsys/gsysModelScene.h"

namespace gsys {

// NON_MATCHING: the original stores the direction parameter's vtable pointer twice because it
// references both the agl library's and the module-local copy of the same template instantiation;
// our build resolves them to a single vtable and therefore does not emit the redundant store. All
// values, sizes and the control flow are otherwise identical.
SpotLightRig::SpotLightRig()
    : mDirection(sead::Vector3f::zero, "Direction", "方向", this),
      mIsFollowDir(true, "IsFollowDir", "向きを追従", this),
      mAngle(0.8, "Angle", "開き角度", "Min=0.01, Max=3.14", this),
      mAngleDamp(1.0, "AngleDamp", "角度減衰", "Min=0, Max=5", this),
      mIsGlare(false, "IsGlare", "グレア有効", this),
      mGlareShape(0, "GlareShape", "グレア形状", this),
      mGlareSize(1.0, "GlareSize", "グレアサイズ", this),
      mGlareDirPower(0.0, "GlareDirPower", "グレア指向性 (ゼロで指向性なし)", this),
      mGlareIntensity(1.0, "GlareIntensity",
                      "グレア強度 (ポイントライトのインテンシティからの比率)", this),
      mGlareDepthOfs(0.0, "GlareDepthOfs", "グレア深度オフセット", this) {}

SpotLightRig::~SpotLightRig() = default;

LightRigObj<SpotLight>* SpotLightRig::alloc_(Model* model) {
    return model->getScene()->getGI().alloc(this);
}

void SpotLightRig::release_(Model* model, int index) {
    model->getScene()->getGI().free(this, model, index);
    mMaterialColor = nullptr;
}

void SpotLightRig::updateObj_(SpotLight* obj, const sead::Matrix34f& mtx,
                              const sead::Color4f& diffuse, const sead::Color4f& specular,
                              const sead::Vector3f& position, f32 length, f32 damp_scale) const {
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

    obj->mIsGlare.ref() = mIsGlare.ref();
    obj->mGlareShape.ref() = mGlareShape.ref();
    obj->mGlareSize.ref() = mGlareSize.ref();
    obj->mGlareDirPower.ref() = mGlareDirPower.ref();
    obj->mGlareIntensity.ref() = mGlareIntensity.ref();
    obj->mGlareDepthOfs.ref() = mGlareDepthOfs.ref();
}

void SpotLightRig::drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                             const sead::Matrix44f& mtx2, int) const {
    for (LightRigObj<SpotLight>& obj : mInstances) {
        agl::utl::DevTools::drawSpotLight(context, obj.mPosition.ref(), obj.mDirection.ref(),
                                          obj.mDiffuseColor.ref(), obj.mAngle.ref(),
                                          obj.mLength.ref(), mtx, mtx2);
    }
}

s32 SpotLightRig::getTypeID() const {
    return sTypeInfo->id;
}

}  // namespace gsys
