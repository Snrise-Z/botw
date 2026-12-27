#include "gsys/gsysMaskedProjLight.h"

#include "Game/seadHostIOPropertyEvent.h"
#include "KingSystem/Graphics/aglLightPrePass.h"

namespace agl::env {

template EnvObj* EnvObj::TypeToID<gsys::MaskedProjLight>::createInstance(sead::Heap*);

}  // namespace agl::env

namespace gsys {

MaskedProjLight::MaskedProjLight()
    : mLightIndex(-1), mPosition(sead::Vector3f::zero, "Position", "位置", this),
      mDirection(sead::Vector3f::ex, "Direction", "向き", this),
      mUp(sead::Vector3f::ey, "Up", "Up", this),
      mProjectionMode(0, "ProjectionMode", "投影モード", this), mNear(0.1f, "Near", "Near", this),
      mFar(1000.0f, "Far", "Far", this), mFovy(1.0f, "Fovy", "Fovy (perspective)", this),
      mAspect(1.0f, "Aspect", "Aspect (perspective)", this),
      mTop(100.0f, "Top", "Top (ortho)", this), mBottom(-100.0f, "Bottom", "Bottom (ortho)", this),
      mLeft(-100.0f, "Left", "Left (ortho)", this), mRight(100.0f, "Right", "Right (ortho)", this),
      mDiffuseColor(sead::Color4f::cWhite, "DiffuseColor", "ディフューズカラー", this),
      mSpecularColor(sead::Color4f::cBlack, "SpecularColor", "スペキュラカラー", this),
      mIntensity(1.0f, "Intensity", "Intensity", this),
      mDistDamp(1.0f, "DistDamp", "距離減衰", this),
      mIsEnableSpecular(true, "IsEnableSpecular", "スペキュラ", this),
      mIsSpecColIsDiffCol(true, "IsSpecColIsDiffCol", "スペキュラ色をディフューズ色と同じにする",
                          this),
      mIsEnableTexture(true, "IsEnableTexture", "テクスチャ投影", this), mTemporarySampler(nullptr),
      mIsTempTextureLoaded(false), mTempTextureFile(nullptr) {}

// NON_MATCHING: semantically identical; only the stack slots chosen for the colour and vector
// temporaries and the ordering of the surrounding loads and multiplications differ. The built
// function is four bytes longer than the original for that reason.
void MaskedProjLight::setToLightPrePassImpl_(agl::lght::LightPrePass* pre_pass, s32 index,
                                             f32 diffuse_scale, f32 specular_scale) {
    mLightIndex = index;

    sead::Color4f specular;
    const f32 diffuse_power = mIntensity.ref() * mDiffuseColor.ref().a;
    sead::Color4f diffuse =
        mDiffuseColor.ref() *
        sead::Color4f(diffuse_power, diffuse_power, diffuse_power, diffuse_power) * diffuse_scale;

    if (mIsEnableSpecular.ref()) {
        if (mIsSpecColIsDiffCol.ref()) {
            const f32 specular_power = mIntensity.ref() * mSpecularColor.ref().a * specular_scale;
            specular = mSpecularColor.ref() * sead::Color4f(specular_power, specular_power,
                                                            specular_power, specular_power);
        } else {
            specular = diffuse;
        }
    } else {
        specular = sead::Color4f::cBlack;
    }

    if (mProjectionMode.ref() == 1) {
        agl::TextureSampler* sampler = nullptr;
        if (mIsEnableTexture.ref()) {
            if (mIsTempTextureLoaded)
                sampler = &mTextureSampler;
            else
                sampler = mTemporarySampler;
        }
        sead::Vector2f texture_scale(1.0f, 1.0f);
        pre_pass->setProjLight_Ortho(
            mLightIndex, mPosition.ref(), mDirection.ref(), mUp.ref(), diffuse, mNear.ref(),
            mFar.ref(), mTop.ref(), mBottom.ref(), mLeft.ref(), mRight.ref(), mDistDamp.ref(),
            mIsEnableSpecular.ref(), specular, sampler, false, sead::Vector2f::zero, texture_scale);
    } else if (mProjectionMode.ref() == 0) {
        agl::TextureSampler* sampler = nullptr;
        if (mIsEnableTexture.ref()) {
            if (mIsTempTextureLoaded)
                sampler = &mTextureSampler;
            else
                sampler = mTemporarySampler;
        }
        sead::Vector2f texture_scale(1.0f, 1.0f);
        pre_pass->setProjLight(mLightIndex, mPosition.ref(), mDirection.ref(), mUp.ref(), diffuse,
                               mNear.ref(), mFar.ref(), mFovy.ref(), mAspect.ref(), mDistDamp.ref(),
                               mIsEnableSpecular.ref(), specular, sampler, false,
                               sead::Vector2f::zero, texture_scale);
    }

    pre_pass->setProjLightShadowType(mLightIndex,
                                     mIsEnablePCF.ref() ?
                                         agl::lght::LightPrePass::ShadowType::PCF :
                                         agl::lght::LightPrePass::ShadowType::Normal,
                                     0.5f);
}

void MaskedProjLight::getLightInfo_(agl::lght::LightPrePass* pre_pass,
                                    agl::lght::LightPrePass::LightInfo* info) const {
    pre_pass->getProjLightInfo(mLightIndex, info);
}

void MaskedProjLight::setShadowMapImpl_(s32 index, agl::lght::LightPrePass* pre_pass,
                                        const agl::TextureSampler* sampler,
                                        const sead::Matrix44f& mtx) const {
    pre_pass->setProjLightShadowMap(mLightIndex, index, sampler, mtx, true);
}

void MaskedProjLight::drawDebugImpl_(agl::DrawContext*, const sead::Matrix34f&,
                                     const sead::Matrix44f&, s32) const {}

void MaskedProjLight::genMessageMaskedLight(sead::hostio::Context* context) {
    mIsEnableSpecular.genMessageParameter(context, mIsEnableSpecular.getMeta());
    mIsEnableTexture.genMessageParameter(context, mIsEnableTexture.getMeta());
    mPosition.genMessageParameter(context, mPosition.getMeta());
    mDirection.genMessageParameter(context, mDirection.getMeta());
    mUp.genMessageParameter(context, mUp.getMeta());
    mDiffuseColor.genMessageParameter(context, mDiffuseColor.getMeta());
    mSpecularColor.genMessageParameter(context, mSpecularColor.getMeta());
    mIsSpecColIsDiffCol.genMessageParameter(context, mIsSpecColIsDiffCol.getMeta());
    mIntensity.genMessageParameter(context, "Min=0");
    mNear.genMessageParameter(context, mNear.getMeta());
    mFar.genMessageParameter(context, mFar.getMeta());
    mDistDamp.genMessageParameter(context, "Min=0");

    switch (mProjectionMode.ref()) {
    case 0:
        mFovy.genMessageParameter(context, "Min=0.01, Max=3.14");
        mAspect.genMessageParameter(context, "Min=0.01");
        break;
    case 1:
        mTop.genMessageParameter(context, "Min=0.01");
        mBottom.genMessageParameter(context, "Max=-0.01");
        mRight.genMessageParameter(context, "Min=0.01");
        mLeft.genMessageParameter(context, "Max=-0.01");
        break;
    }
}

// NON_MATCHING: semantically identical; the compiler lays the two branches out in a different
// block order from the original, so only the branch layout differs.
void MaskedProjLight::listenPropertyEventMaskedLight(const sead::hostio::PropertyEvent* event,
                                                     sead::hostio::Reflexible*) {
    if (event->mProperty == reinterpret_cast<void*>(1001)) {
        mIsTempTextureLoaded = false;
    } else if (event->mProperty == reinterpret_cast<void*>(1000)) {
        loadTempTextureFromFile();
    }
}

s32 MaskedProjLight::getTypeID() const {
    return sTypeInfo->id;
}

}  // namespace gsys
