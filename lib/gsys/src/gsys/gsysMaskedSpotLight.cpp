#include "gsys/gsysMaskedSpotLight.h"

#include <utility/aglDevTools.h>

#include "KingSystem/Graphics/aglLightPrePass.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelScene.h"

namespace gsys {

MaskedSpotLight::MaskedSpotLight()
    : mLightIndex(-1), mPosition(sead::Vector3f::zero, "Position", "位置", this),
      mDirection(sead::Vector3f::ex, "Direction", "向き", this),
      mAngle(0.45, "Angle", "開き(rad)", this), mLength(40.0, "Length", "長さ", this),
      mDiffuseColor(sead::Color4f::cWhite, "Color", "ディフューズ", this),
      mSpecularColor(sead::Color4f::cBlack, "SpecularColor", "スペキュラカラー", this),
      mIntensity(1.0, "Intensity", "Intensity", this), mDistDamp(1.0, "DistDamp", "距離減衰", this),
      mAngleDamp(0.5, "AngleDamp", "角度減衰", this),
      mIsEnableSpecular(true, "IsEnableSpecular", "スペキュラ", this),
      mIsSpecColIsDiffCol(true, "IsSpecColIsDiffCol",
                          "スペキュラカラーをディフーズカラーと同じにする", this) {}

MaskedSpotLight::~MaskedSpotLight() = default;

// NON_MATCHING: semantically identical; the compiler assigns the colour temporaries to different
// stack slots than the original, so only the instructions addressing those slots differ.
void MaskedSpotLight::setToLightPrePassImpl_(agl::lght::LightPrePass* pre_pass, s32 index,
                                             f32 diffuse_scale, f32 specular_scale) {
    mLightIndex = index;

    sead::Color4f specular;
    const f32 diffuse_power = mIntensity.ref() * mDiffuseColor.ref().a;
    sead::Color4f diffuse =
        mDiffuseColor.ref() *
        sead::Color4f(diffuse_power, diffuse_power, diffuse_power, diffuse_power) * diffuse_scale;

    bool enable_specular;
    if (mIsEnableSpecular.ref()) {
        if (mIsSpecColIsDiffCol.ref()) {
            const f32 specular_power = mIntensity.ref() * mSpecularColor.ref().a * specular_scale;
            specular = mSpecularColor.ref() * sead::Color4f(specular_power, specular_power,
                                                            specular_power, specular_power);
            enable_specular = mIsEnableSpecular.ref();
        } else {
            specular = diffuse;
            enable_specular = true;
        }
    } else {
        specular = sead::Color4f::cBlack;
        enable_specular = false;
    }

    pre_pass->setSpotLight(mLightIndex, mPosition.ref(), mDirection.ref(), mAngle.ref(),
                           mLength.ref(), diffuse, mDistDamp.ref(), mAngleDamp.ref(),
                           enable_specular, specular);

    pre_pass->setSpotLightShadowType(mLightIndex,
                                     mIsEnablePCF.ref() ?
                                         agl::lght::LightPrePass::ShadowType::PCF :
                                         agl::lght::LightPrePass::ShadowType::Normal,
                                     0.5f);
}

void MaskedSpotLight::getLightInfo_(agl::lght::LightPrePass* pre_pass,
                                    agl::lght::LightPrePass::LightInfo* info) const {
    pre_pass->getSpotLightInfo(mLightIndex, info);
}

void MaskedSpotLight::setShadowMapImpl_(s32 index, agl::lght::LightPrePass* pre_pass,
                                        const agl::TextureSampler* sampler,
                                        const sead::Matrix44f& mtx) const {
    pre_pass->setSpotLightShadowMap(mLightIndex, index, sampler, mtx, false);
}

void MaskedSpotLight::drawDebugImpl_(agl::DrawContext*, const sead::Matrix34f&,
                                     const sead::Matrix44f&, s32) const {}

s32 MaskedSpotLight::getTypeID() const {
    return sTypeInfo->id;
}

// NON_MATCHING: the instruction sequence is identical; the original reserves 0x110 bytes of unused
// stack and saves one extra callee-saved register, so only the stack offset of the SafeString
// temporaries differs.
void MaskedSpotLight::genMessageMaskedLight(sead::hostio::Context* context) {
    mIsEnableSpecular.genMessageParameter(context, mIsEnableSpecular.getMeta());
    mPosition.genMessageParameter(context, mPosition.getMeta());
    mDirection.genMessageParameter(context, mDirection.getMeta());
    mDiffuseColor.genMessageParameter(context, mDiffuseColor.getMeta());
    mSpecularColor.genMessageParameter(context, mSpecularColor.getMeta());
    mIsSpecColIsDiffCol.genMessageParameter(context, mIsSpecColIsDiffCol.getMeta());
    mIntensity.genMessageParameter(context, "Min=0");
    mAngle.genMessageParameter(context, "Min=0.01, Max=1.57");
    mLength.genMessageParameter(context, agl::utl::DevTools::getStringMinMax(0.0f, 10.0f));
    mDistDamp.genMessageParameter(context, "Min=0");
    mAngleDamp.genMessageParameter(context, "Min=0");
}

void MaskedSpotLight::listenPropertyEventMaskedLight(const sead::hostio::PropertyEvent*,
                                                     sead::hostio::Reflexible*) {}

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
