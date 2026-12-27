#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <environment/aglEnvObj.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysINamedObj.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
}

namespace agl::lght {

class LightPrePass;

}  // namespace agl::lght

namespace agl::env {

class PointLight : public EnvObj {
public:
    SEAD_RTTI_OVERRIDE(PointLight, EnvObj)

    PointLight();
    ~PointLight() override;

    void initialize(s32 num_views, sead::Heap* heap) override;
    void updateView(const ViewData& view, s32 index) override;
    void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                   const sead::Matrix44f& mtx2, s32 index) const override;
    virtual s32 getTypeID() const;

    static const TypeInfo* sTypeInfo;

    agl::utl::Parameter<sead::Color4f> mDiffuseColor;   // 0x110
    agl::utl::Parameter<sead::Color4f> mSpecularColor;  // 0x138
    agl::utl::Parameter<sead::Vector3f> mPosition;      // 0x160
    agl::utl::Parameter<f32> mRadius;                   // 0x188
    agl::utl::Parameter<f32> mIntensity;                // 0x1a8
    agl::utl::Parameter<f32> mDampParam;                // 0x1c8
    sead::Buffer<sead::Vector3f> mViewPositions;        // 0x1e8
};
KSYS_CHECK_SIZE_NX150(PointLight, 0x1f8);

}  // namespace agl::env

#include "gsys/gsysLightRigObj.h"

namespace gsys {

class PointLight : public agl::env::PointLight {
public:
    PointLight();
    ~PointLight() override = default;

    virtual void setToLightPrePass(agl::lght::LightPrePass* pre_pass, s32 index, f32 diffuse_scale,
                                   f32 specular_scale) const;

public:
    agl::utl::Parameter<f32> mSpecularSize;         // 0x1f8
    agl::utl::Parameter<bool> mIsGlare;             // 0x218
    agl::utl::Parameter<s32> mGlareShape;           // 0x238
    agl::utl::Parameter<f32> mGlareSize;            // 0x258
    agl::utl::Parameter<f32> mGlareDirPower;        // 0x278
    agl::utl::Parameter<sead::Vector3f> mGlareDir;  // 0x298
    agl::utl::Parameter<f32> mGlareIntensity;       // 0x2c0
    agl::utl::Parameter<f32> mGlareDepthOfs;        // 0x2e0
};
KSYS_CHECK_SIZE_NX150(PointLight, 0x300);

extern template class LightRigObj<PointLight>;

}  // namespace gsys
