#include "gsys/gsysSpotLight.h"

#include "KingSystem/Graphics/aglLightPrePass.h"

namespace gsys {

SpotLight::SpotLight()
    : mIsGlare(false, "IsGlare", "グレア有効", this),
      mGlareShape(0, "GlareShape", "グレア形状", this),
      mGlareSize(10.0, "GlareSize", "グレアサイズ", this),
      mGlareDirPower(0.0, "GlareDirPower", "グレア指向性", this),
      mGlareIntensity(1.0, "GlareIntensity", "グレア強度", this),
      mGlareDepthOfs(0.0, "GlareDepthOfs", "グレア深度オフセット", this) {}

SpotLight::~SpotLight() = default;

void SpotLight::setToLightPrePass(agl::lght::LightPrePass* pre_pass, s32 index, f32 diffuse_scale,
                                  f32 specular_scale) const {
    const f32 intensity = mIntensity.ref();
    const f32 diffuse_power = intensity * mDiffuseColor.ref().a * diffuse_scale;
    const f32 specular_power = intensity * mSpecularColor.ref().a * specular_scale;

    sead::Color4f diffuse = mDiffuseColor.ref() * diffuse_power;
    sead::Color4f specular = mSpecularColor.ref() * specular_power;

    pre_pass->setSpotLight(index, mPosition.ref(), mDirection.ref(), mAngle.ref(), mLength.ref(),
                           diffuse, mDistDamp.ref(), mAngleDamp.ref(), true, specular);
}

}  // namespace gsys
