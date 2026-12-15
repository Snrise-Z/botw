#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <environment/aglEnvObj.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>

#include "KingSystem/Graphics/aglLightPrePass.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysMaskedLight.h"

namespace sead {
class Heap;
namespace hostio {
class Context;
class PropertyEvent;
class Reflexible;
}  // namespace hostio
}  // namespace sead

namespace gsys {

/// A light projected with a perspective or orthographic frustum. The projection can optionally
/// be masked with a texture whose shadow map is rendered by the model scene.
class MaskedProjLight : public MaskedLight {
public:
    SEAD_RTTI_OVERRIDE(MaskedProjLight, MaskedLight)

    MaskedProjLight();
    ~MaskedProjLight() override;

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
    // virtual void genMessageMaskedLight(sead::hostio::Context* context) override;
    //   postponed: needs agl::utl::ParameterBase::genMessageParameter, which lib/agl hides
    //   behind SEAD_DEBUG (not defined by this build).
    // virtual void listenPropertyEventMaskedLight(sead::hostio::Reflexible* reflexible,
    //                                             const sead::hostio::PropertyEvent* event)
    //                                             override;
    //   postponed: its other branch calls loadTempTextureFromFile().

    /// Loads the temporary projection texture selected through the host-io file dialog and
    /// applies it to mTextureSampler.
    // bool loadTempTextureFromFile();
    //   postponed: needs agl::detail::FileIOMgr::getFileDevice(); mFileDevice is private.

    static const agl::env::TypeInfo* sTypeInfo;

private:
    s32 mLightIndex;  // 0x2c0

public:
    agl::utl::Parameter<sead::Vector3f> mPosition;      // 0x2c8
    agl::utl::Parameter<sead::Vector3f> mDirection;     // 0x2f0
    agl::utl::Parameter<sead::Vector3f> mUp;            // 0x318
    agl::utl::Parameter<s32> mProjectionMode;           // 0x340
    agl::utl::Parameter<f32> mNear;                     // 0x360
    agl::utl::Parameter<f32> mFar;                      // 0x380
    agl::utl::Parameter<f32> mFovy;                     // 0x3a0
    agl::utl::Parameter<f32> mAspect;                   // 0x3c0
    agl::utl::Parameter<f32> mTop;                      // 0x3e0
    agl::utl::Parameter<f32> mBottom;                   // 0x400
    agl::utl::Parameter<f32> mLeft;                     // 0x420
    agl::utl::Parameter<f32> mRight;                    // 0x440
    agl::utl::Parameter<sead::Color4f> mDiffuseColor;   // 0x460
    agl::utl::Parameter<sead::Color4f> mSpecularColor;  // 0x488
    agl::utl::Parameter<f32> mIntensity;                // 0x4b0
    agl::utl::Parameter<f32> mDistDamp;                 // 0x4d0
    agl::utl::Parameter<bool> mIsEnableSpecular;        // 0x4f0
    agl::utl::Parameter<bool> mIsSpecColIsDiffCol;      // 0x510
    agl::utl::Parameter<bool> mIsEnableTexture;         // 0x530
    agl::TextureSampler* mTemporarySampler;             // 0x550
    bool mIsTempTextureLoaded;                          // 0x558
    void* mTempTextureFile;                             // 0x560
    agl::TextureData mTextureData;                      // 0x568
    agl::TextureSampler mTextureSampler;                // 0x690
};
KSYS_CHECK_SIZE_NX150(MaskedProjLight, 0x800);

// TODO
class MaskedProjLightRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;
};

}  // namespace gsys
