#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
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

// TODO: this type is nested inside agl::env::EnvObj, which has not been decompiled yet.
struct ViewData;

// TODO: this class has not been decompiled yet. The interface of agl::env::EnvObj is
// declared here so that gsys::SpotLight has the correct vtable layout; the members that
// gsys::SpotLight uses are declared as well.
class SpotLight : public agl::utl::IParameterObj, public agl::utl::INamedObj {
public:
    SpotLight();
    virtual ~SpotLight();

    virtual bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* info) const;
    virtual const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo() const;
    virtual void initialize(int, sead::Heap*);
    virtual void update();
    virtual void updateView(const ViewData& view, int index);
    virtual void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                           const sead::Matrix44f& mtx2, int index) const;
    virtual void callbackLoadData();
    virtual const sead::SafeString& getEnvObjName() const;
    virtual const sead::SafeString& getGroupName() const;
    virtual const sead::SafeString& getObjName() const;
    virtual bool isHostIOEnabled() const;
    virtual s32 getObjType() const;
    virtual void copyFromImpl_(const EnvObj& other);
    virtual s16 getTypeID() const;

protected:
    // Data inherited from agl::env::EnvObj, which has not been decompiled yet.
    u8 _38[0xd8];  // 0x38

    agl::utl::Parameter<sead::Color4f> mDiffuseColor;   // 0x110
    agl::utl::Parameter<sead::Color4f> mSpecularColor;  // 0x138
    agl::utl::Parameter<f32> mIntensity;                // 0x160
    agl::utl::Parameter<f32> mLength;                   // 0x180
    agl::utl::Parameter<sead::Vector3f> mDirection;     // 0x1a0
    agl::utl::Parameter<sead::Vector3f> mPosition;      // 0x1c8
    agl::utl::Parameter<f32> mAngle;                    // 0x1f0
    agl::utl::Parameter<f32> mDistDamp;                 // 0x210
    agl::utl::Parameter<f32> mAngleDamp;                // 0x230
    u8 _250[0x20];                                      // 0x250
};
KSYS_CHECK_SIZE_NX150(SpotLight, 0x270);

}  // namespace agl::env

#include "gsys/gsysLightRigObj.h"

namespace gsys {

class SpotLight : public agl::env::SpotLight {
public:
    SpotLight();
    ~SpotLight() override;

    virtual void setToLightPrePass(agl::lght::LightPrePass* pre_pass, s32 index, f32 diffuse_scale,
                                   f32 specular_scale) const;

private:
    agl::utl::Parameter<bool> mIsGlare;        // 0x270
    agl::utl::Parameter<s32> mGlareShape;      // 0x290
    agl::utl::Parameter<f32> mGlareSize;       // 0x2b0
    agl::utl::Parameter<f32> mGlareDirPower;   // 0x2d0
    agl::utl::Parameter<f32> mGlareIntensity;  // 0x2f0
    agl::utl::Parameter<f32> mGlareDepthOfs;   // 0x310
};
KSYS_CHECK_SIZE_NX150(SpotLight, 0x330);

// TODO
class SpotLightRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;

    using Light = SpotLight;

    u8 _00[0x260];                                        // 0x000
    sead::OffsetList<LightRigObj<SpotLight>> mInstances;  // 0x260
};

}  // namespace gsys
