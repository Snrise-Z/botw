#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <utility/aglParameter.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysLightRig.h"
#include "gsys/gsysPointLight.h"

namespace agl {
class DrawContext;
}

namespace gsys {

/// Owns the list of point light rig objects bound to a model and applies the rig parameters to
/// them every frame.
class PointLightRig : public LightRig<PointLight> {
public:
    SEAD_RTTI_OVERRIDE(PointLightRig, ModelRigRttiBase)

    PointLightRig();
    ~PointLightRig() override;

    void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                   const sead::Matrix44f& mtx2, int index) const override;

    s32 getTypeID() const override;

    static const agl::env::TypeInfo* sTypeInfo;

protected:
    LightRigObj<PointLight>* alloc_(Model* model) override;
    void release_(Model* model, int index) override;
    void updateObj_(PointLight* obj, const sead::Matrix34f& mtx, const sead::Color4f& diffuse,
                    const sead::Color4f& specular, const sead::Vector3f& position, f32 radius,
                    f32 specular_scale) const override;

private:
    agl::utl::Parameter<f32> mSpecularSize;         // 0x4a8
    agl::utl::Parameter<bool> mIsGlare;             // 0x4c8
    agl::utl::Parameter<s32> mGlareShape;           // 0x4e8
    agl::utl::Parameter<f32> mGlareSize;            // 0x508
    agl::utl::Parameter<f32> mGlareDirPower;        // 0x528
    agl::utl::Parameter<sead::Vector3f> mGlareDir;  // 0x548
    agl::utl::Parameter<f32> mGlareIntensity;       // 0x570
    agl::utl::Parameter<f32> mGlareDepthOfs;        // 0x590
};
KSYS_CHECK_SIZE_NX150(PointLightRig, 0x5b0);

}  // namespace gsys
