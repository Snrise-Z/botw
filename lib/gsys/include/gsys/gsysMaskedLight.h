#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>

#include "KingSystem/Graphics/aglLightPrePass.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelRigRttiBase.h"

namespace agl {
class DrawContext;
class TextureSampler;
}  // namespace agl

namespace sead {
class Heap;
namespace hostio {
class Context;
class PropertyEvent;
class Reflexible;
}  // namespace hostio
}  // namespace sead

namespace gsys {

class ModelSceneShadow;

/// Shadow-related base of the masked lights. Masked lights are spot or projection lights whose
/// shadow map is drawn by the model scene instead of the normal light pre-pass.
class MaskedLight : public agl::env::EnvObj {
public:
    SEAD_RTTI_OVERRIDE(MaskedLight, ModelRigRttiBase)

    MaskedLight();
    ~MaskedLight() override;

    virtual void initialize(s32 index, sead::Heap* heap) override;
    virtual void update() override;
    virtual void updateView(const agl::env::EnvObj::ViewData& view, s32 index) override;
    virtual void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                           const sead::Matrix44f& mtx2, s32 index) const override;

    virtual s32 getTypeID() const;
    virtual void initializeImpl_(s32 index, sead::Heap* heap);
    virtual void setToLightPrePassImpl_(agl::lght::LightPrePass* pre_pass, s32 index,
                                        f32 diffuse_scale, f32 specular_scale);
    virtual void updateImpl_();
    virtual void updateViewImpl_(const sead::Matrix34f& mtx, const sead::Matrix44f& mtx2,
                                 s32 index);
    virtual void getLightInfo_(agl::lght::LightPrePass* pre_pass,
                               agl::lght::LightPrePass::LightInfo* info) const;
    virtual void setShadowMapImpl_(s32 index, agl::lght::LightPrePass* pre_pass,
                                   const agl::TextureSampler* sampler,
                                   const sead::Matrix44f& mtx) const;
    virtual void drawDebugImpl_(agl::DrawContext* context, const sead::Matrix34f& mtx,
                                const sead::Matrix44f& mtx2, s32 index) const;
    virtual void genMessageMaskedLight(sead::hostio::Context* context);
    virtual void listenPropertyEventMaskedLight(const sead::hostio::PropertyEvent* event,
                                                sead::hostio::Reflexible* reflexible);

    /// The type info of the masked light that EnvObjMgr registers through registClass.
    static const agl::env::TypeInfo* sTypeInfo;

    void setToLightPrePass(s32 index, f32 diffuse_scale, f32 specular_scale);
    void getLightViewMtx(sead::Matrix34f* mtx) const;
    void getLightProjectionMtx(sead::Matrix44f* mtx) const;
    void setShadowMap(s32 index, const agl::TextureSampler* sampler,
                      const sead::Matrix44f& mtx) const;
    bool assignModelSceneShadow(bool enable) const;

    /// Sets the light pre-pass the masked light uploads its data to.
    void setLightPrePass(agl::lght::LightPrePass* pre_pass) { mLightPrePass = pre_pass; }

protected:
    /// The light pre-pass the masked light uploads its data to; set by the scene.
    agl::lght::LightPrePass* mLightPrePass;  // 0x110
    ModelSceneShadow* mModelSceneShadow;     // 0x118
    s32 mIndex;                              // 0x120

public:
    agl::utl::Parameter<bool> mIsEnableShadow;             // 0x128
    agl::utl::Parameter<bool> mIsEnablePCF;                // 0x148
    agl::utl::Parameter<bool> mIsEnableShadowDepthClamp;   // 0x168
    agl::utl::Parameter<s32> mEnableShadowCtx;             // 0x188
    u32 _1a8;                                              // 0x1a8
    u32 _1ac;                                              // 0x1ac
    agl::utl::Parameter<bool> mIsLightViewOverride;        // 0x1b0
    agl::utl::Parameter<sead::Vector3f> mLightViewTrans;   // 0x1d0
    agl::utl::Parameter<sead::Vector3f> mLightViewRotate;  // 0x1f8
    agl::utl::Parameter<bool> mIsLightProjOverride;        // 0x220
    agl::utl::Parameter<f32> mLightProjNear;               // 0x240
    agl::utl::Parameter<f32> mLightProjFar;                // 0x260
    agl::utl::Parameter<f32> mLightProjAspect;             // 0x280
    agl::utl::Parameter<f32> mLightProjFovy;               // 0x2a0
};
KSYS_CHECK_SIZE_NX150(MaskedLight, 0x2c0);

}  // namespace gsys
