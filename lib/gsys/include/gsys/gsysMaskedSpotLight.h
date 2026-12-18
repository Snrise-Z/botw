#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <environment/aglEnvObj.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysLightRig.h"
#include "gsys/gsysLightRigObj.h"
#include "gsys/gsysMaskedLight.h"

namespace agl {
class DrawContext;
}

namespace gsys {

/// A spot light whose shadow map is rendered by the model scene. The light itself is fed to the
/// light pre-pass from setToLightPrePassImpl_.
class MaskedSpotLight : public MaskedLight {
public:
    SEAD_RTTI_OVERRIDE(MaskedSpotLight, MaskedLight)

    MaskedSpotLight();
    ~MaskedSpotLight() override;

    virtual void setToLightPrePassImpl_(agl::lght::LightPrePass* pre_pass, s32 index,
                                        f32 diffuse_scale, f32 specular_scale) override;
    virtual void getLightInfo_(agl::lght::LightPrePass* pre_pass,
                               agl::lght::LightPrePass::LightInfo* info) const override;
    virtual void setShadowMapImpl_(s32 index, agl::lght::LightPrePass* pre_pass,
                                   const agl::TextureSampler* sampler,
                                   const sead::Matrix44f& mtx) const override;
    virtual void drawDebugImpl_(agl::DrawContext* context, const sead::Matrix34f& mtx,
                                const sead::Matrix44f& mtx2, s32 index) const override;
    virtual s32 getTypeID() const override;
    virtual void genMessageMaskedLight(sead::hostio::Context* context) override;
    virtual void listenPropertyEventMaskedLight(const sead::hostio::PropertyEvent* event,
                                                sead::hostio::Reflexible* reflexible) override;

    static const agl::env::TypeInfo* sTypeInfo;

private:
    s32 mLightIndex;  // 0x2c0

public:
    agl::utl::Parameter<sead::Vector3f> mPosition;      // 0x2c8
    agl::utl::Parameter<sead::Vector3f> mDirection;     // 0x2f0
    agl::utl::Parameter<f32> mAngle;                    // 0x318
    agl::utl::Parameter<f32> mLength;                   // 0x338
    agl::utl::Parameter<sead::Color4f> mDiffuseColor;   // 0x358
    agl::utl::Parameter<sead::Color4f> mSpecularColor;  // 0x380
    agl::utl::Parameter<f32> mIntensity;                // 0x3a8
    agl::utl::Parameter<f32> mDistDamp;                 // 0x3c8
    agl::utl::Parameter<f32> mAngleDamp;                // 0x3e8
    agl::utl::Parameter<bool> mIsEnableSpecular;        // 0x408
    agl::utl::Parameter<bool> mIsSpecColIsDiffCol;      // 0x428
};
KSYS_CHECK_SIZE_NX150(MaskedSpotLight, 0x448);

/// Owns the list of the masked spot light rig objects bound to a model and applies the rig
/// parameters to them every frame.
class MaskedSpotLightRig : public LightRig<MaskedSpotLight> {
public:
    SEAD_RTTI_OVERRIDE(MaskedSpotLightRig, ModelRigRttiBase)

    MaskedSpotLightRig();
    ~MaskedSpotLightRig() override;

    void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                   const sead::Matrix44f& mtx2, int index) const override;

    s32 getTypeID() const override;

    static const agl::env::TypeInfo* sTypeInfo;

protected:
    LightRigObj<MaskedSpotLight>* alloc_(Model* model) override;
    void release_(Model* model, int index) override;
    void updateObj_(MaskedSpotLight* obj, const sead::Matrix34f& mtx, const sead::Color4f& diffuse,
                    const sead::Color4f& specular, const sead::Vector3f& position, f32 length,
                    f32 damp_scale) const override;

private:
    agl::utl::Parameter<sead::Vector3f> mDirection;  // 0x4a8
    agl::utl::Parameter<bool> mIsFollowDir;          // 0x4d0
    agl::utl::Parameter<f32> mAngle;                 // 0x4f0
    agl::utl::Parameter<f32> mAngleDamp;             // 0x510
    bool mIsEnableShadow;                            // 0x530
};
KSYS_CHECK_SIZE_NX150(MaskedSpotLightRig, 0x538);

extern template class LightRigObj<MaskedSpotLight>;

}  // namespace gsys
