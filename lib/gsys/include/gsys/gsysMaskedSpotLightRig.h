#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>
#include <gfx/seadColor.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <utility/aglParameter.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysLightRig.h"
#include "gsys/gsysMaskedSpotLight.h"

namespace agl {
class DrawContext;
}

namespace gsys {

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

}  // namespace gsys
