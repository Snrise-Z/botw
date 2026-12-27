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

class SpotLight : public EnvObj {
public:
    SEAD_RTTI_OVERRIDE(SpotLight, EnvObj)

    SpotLight();
    ~SpotLight() override;

    void initialize(s32 num_views, sead::Heap* heap) override;
    void updateView(const ViewData& view, s32 index) override;
    void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                   const sead::Matrix44f& mtx2, s32 index) const override;
    virtual s32 getTypeID() const;

    static const TypeInfo* sTypeInfo;

    agl::utl::Parameter<sead::Color4f> mDiffuseColor;   // 0x110
    agl::utl::Parameter<sead::Color4f> mSpecularColor;  // 0x138
    agl::utl::Parameter<f32> mIntensity;                // 0x160
    agl::utl::Parameter<f32> mLength;                   // 0x180
    agl::utl::ParameterDirection3f mDirection;          // 0x1a0
    agl::utl::Parameter<sead::Vector3f> mPosition;      // 0x1c8
    agl::utl::Parameter<f32> mAngle;                    // 0x1f0
    agl::utl::Parameter<f32> mDistDamp;                 // 0x210
    agl::utl::Parameter<f32> mAngleDamp;                // 0x230
    sead::Buffer<sead::Vector3f> mViewDirections;       // 0x250
    sead::Buffer<sead::Vector3f> mViewPositions;        // 0x260
};
KSYS_CHECK_SIZE_NX150(SpotLight, 0x270);

}  // namespace agl::env

#include "gsys/gsysLightRigObj.h"

namespace gsys {

class SpotLight : public agl::env::SpotLight {
public:
    SpotLight();
    ~SpotLight() override = default;

    virtual void setToLightPrePass(agl::lght::LightPrePass* pre_pass, s32 index, f32 diffuse_scale,
                                   f32 specular_scale) const;

public:
    agl::utl::Parameter<bool> mIsGlare;        // 0x270
    agl::utl::Parameter<s32> mGlareShape;      // 0x290
    agl::utl::Parameter<f32> mGlareSize;       // 0x2b0
    agl::utl::Parameter<f32> mGlareDirPower;   // 0x2d0
    agl::utl::Parameter<f32> mGlareIntensity;  // 0x2f0
    agl::utl::Parameter<f32> mGlareDepthOfs;   // 0x310
};
KSYS_CHECK_SIZE_NX150(SpotLight, 0x330);

extern template class LightRigObj<SpotLight>;

}  // namespace gsys
