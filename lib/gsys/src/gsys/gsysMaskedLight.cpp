#include "gsys/gsysMaskedLight.h"

#include <gfx/seadCamera.h>
#include <gfx/seadProjection.h>

#include "KingSystem/Graphics/aglLightPrePass.h"
#include "gsys/gsysMaskedProjLight.h"
#include "gsys/gsysMaskedSpotLight.h"
#include "gsys/gsysModelSceneShadow.h"

namespace agl::env {

template EnvObj* EnvObj::TypeToID<gsys::MaskedLight>::createInstance(sead::Heap*);

}  // namespace agl::env

namespace gsys {

MaskedLight::MaskedLight()
    : mLightPrePass(nullptr), mModelSceneShadow(nullptr), mIndex(0),
      mIsEnableShadow(true, "IsEnableShadow", "影", this),
      mIsEnablePCF(false, "IsEnablePCF", "ソフトシャドウ", this),
      mIsEnableShadowDepthClamp(false, "IsEnableShadowDepthClamp", "シャドウのデプスクランプ有効",
                                this),
      mEnableShadowCtx(0xff, "EnableShadowCtx", "視点毎の影", this), _1a8(0x100), _1ac(0x100),
      mIsLightViewOverride(false, "IsLightViewOverride", "ライトビューオフセット", this),
      mLightViewTrans(sead::Vector3f(0.0f, 0.0f, 0.0f), "LightViewTrans", "Trans", this),
      mLightViewRotate(sead::Vector3f(0.0f, 0.0f, 0.0f), "LightViewRotate", "Rotate", this),
      mIsLightProjOverride(false, "IsLightProjOverride", "ライトプロジェクション上書き", this),
      mLightProjNear(0.1, "LightProjNear", "Near", this),
      mLightProjFar(10.0, "LightProjFar", "Far", this),
      mLightProjAspect(1.0, "LightProjAspect", "Aspect", this),
      mLightProjFovy(0.6, "LightProjFovy", "Fovy", this) {}

// The destructors of the masked lights are defined in this one translation unit on purpose: the
// compiler then inlines MaskedLight's destructor into the derived ones (as the original binary
// does) while still emitting the complete-object destructor of MaskedLight, which defining it
// inline would not.
MaskedLight::~MaskedLight() = default;
MaskedSpotLight::~MaskedSpotLight() = default;
MaskedProjLight::~MaskedProjLight() = default;

void MaskedLight::initialize(s32 index, sead::Heap* heap) {
    mIndex = index;
    initializeImpl_(index, heap);
}

void MaskedLight::update() {
    if (mLightPrePass != nullptr)
        updateImpl_();
}

void MaskedLight::updateView(const agl::env::EnvObj::ViewData& view, s32 index) {
    if (mLightPrePass != nullptr)
        updateViewImpl_(view.mViewMtx, view.mProjMtx, index);
}

void MaskedLight::setToLightPrePass(s32 index, f32 diffuse_scale, f32 specular_scale) {
    if (mLightPrePass == nullptr || !isEnable())
        return;

    setToLightPrePassImpl_(mLightPrePass, index, diffuse_scale, specular_scale);
}

void MaskedLight::getLightViewMtx(sead::Matrix34f* mtx) const {
    agl::lght::LightPrePass::LightInfo info;
    getLightInfo_(mLightPrePass, &info);

    sead::LookAtCamera camera(info.mPosition, info.mPosition + info.mDirection, info.mUp);
    camera.updateViewMatrix();
    *mtx = camera.getMatrix();

    if (mIsLightViewOverride.ref()) {
        sead::Matrix34f rot;
        rot.makeRT(mLightViewRotate.ref(), mLightViewTrans.ref());
        mtx->setMul(rot, *mtx);
    }
}

void MaskedLight::getLightProjectionMtx(sead::Matrix44f* mtx) const {
    agl::lght::LightPrePass::LightInfo info;
    getLightInfo_(mLightPrePass, &info);

    switch (info.mIsOrtho) {
    case 0: {
        if (mIsLightProjOverride.ref()) {
            sead::PerspectiveProjection projection(mLightProjNear.ref(), mLightProjFar.ref(),
                                                   mLightProjFovy.ref(), mLightProjAspect.ref());
            *mtx = projection.getProjectionMatrix();
        } else {
            sead::PerspectiveProjection projection(info.mNear, info.mFar, info.mFovy, info.mAspect);
            *mtx = projection.getProjectionMatrix();
        }
        break;
    }
    case 1: {
        sead::OrthoProjection projection(info.mNear, info.mFar, info.mTop, info.mBottom, info.mLeft,
                                         info.mRight);
        *mtx = projection.getProjectionMatrix();
        break;
    }
    }
}

void MaskedLight::setShadowMap(s32 index, const agl::TextureSampler* sampler,
                               const sead::Matrix44f& mtx) const {
    if (mLightPrePass == nullptr)
        return;

    if (!mIsEnableShadow.ref() || (mEnableShadowCtx.ref() & (1 << index)) <= 0) {
        setShadowMapImpl_(index, mLightPrePass, nullptr, mtx);
        return;
    }

    setShadowMapImpl_(index, mLightPrePass, sampler, mtx);
}

void MaskedLight::drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                            const sead::Matrix44f& mtx2, s32 index) const {
    drawDebugImpl_(context, mtx, mtx2, index);
}

bool MaskedLight::assignModelSceneShadow(bool enable) const {
    if (mModelSceneShadow == nullptr)
        return false;

    const bool is_enable = mModelSceneShadow->isEnableMaskedLightShadow(this);

    if (enable && mIsEnableShadow.ref() && isEnable()) {
        if (!is_enable)
            return mModelSceneShadow->enableMaskedLightShadow(this);
    } else if (is_enable) {
        return mModelSceneShadow->disableMaskedLightShadow(this);
    }

    return true;
}

s32 MaskedLight::getTypeID() const {
    return sTypeInfo->id;
}

void MaskedLight::initializeImpl_(s32, sead::Heap*) {}

void MaskedLight::setToLightPrePassImpl_(agl::lght::LightPrePass*, s32, f32, f32) {}

void MaskedLight::updateImpl_() {}

void MaskedLight::updateViewImpl_(const sead::Matrix34f&, const sead::Matrix44f&, s32) {}

void MaskedLight::getLightInfo_(agl::lght::LightPrePass*,
                                agl::lght::LightPrePass::LightInfo*) const {}

void MaskedLight::setShadowMapImpl_(s32, agl::lght::LightPrePass*, const agl::TextureSampler*,
                                    const sead::Matrix44f&) const {}

void MaskedLight::drawDebugImpl_(agl::DrawContext*, const sead::Matrix34f&, const sead::Matrix44f&,
                                 s32) const {}

void MaskedLight::genMessageMaskedLight(sead::hostio::Context*) {}

void MaskedLight::listenPropertyEventMaskedLight(const sead::hostio::PropertyEvent*,
                                                 sead::hostio::Reflexible*) {}

}  // namespace gsys
