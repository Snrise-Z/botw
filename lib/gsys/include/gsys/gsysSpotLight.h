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
#include "gsys/gsysLightRig.h"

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

// TODO: this class has not been decompiled yet. Only the interface and members that
// gsys::SpotLight uses are declared here.
class SpotLight : public EnvObj {
public:
    SpotLight();
    ~SpotLight() override;

    virtual bool
    checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* info) const override;
    virtual const sead::RuntimeTypeInfo::Interface* getRuntimeTypeInfo() const override;
    virtual void initialize(int, sead::Heap*) override;
    virtual void update() override;
    virtual void updateView(const ViewData& view, int index) override;
    virtual void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                           const sead::Matrix44f& mtx2, int index) const override;
    virtual void callbackLoadData() override;
    virtual const sead::SafeString& getEnvObjName() const override;
    virtual const sead::SafeString& getGroupName() const override;
    virtual const sead::SafeString& getObjName() const override;
    virtual bool isHostIOEnabled() const override;
    virtual s32 getObjType() const override;
    virtual void copyFromImpl_(const EnvObj& other) override;
    virtual s32 getTypeID() const;

public:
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

public:
    agl::utl::Parameter<bool> mIsGlare;        // 0x270
    agl::utl::Parameter<s32> mGlareShape;      // 0x290
    agl::utl::Parameter<f32> mGlareSize;       // 0x2b0
    agl::utl::Parameter<f32> mGlareDirPower;   // 0x2d0
    agl::utl::Parameter<f32> mGlareIntensity;  // 0x2f0
    agl::utl::Parameter<f32> mGlareDepthOfs;   // 0x310
};
KSYS_CHECK_SIZE_NX150(SpotLight, 0x330);

/// Owns the list of spot light rig objects bound to a model and applies the rig parameters to them
/// every frame.
class SpotLightRig : public LightRig<SpotLight> {
public:
    SEAD_RTTI_OVERRIDE(SpotLightRig, ModelRigRttiBase)

    SpotLightRig();
    ~SpotLightRig() override;

    void drawDebug(agl::DrawContext* context, const sead::Matrix34f& mtx,
                   const sead::Matrix44f& mtx2, int index) const override;

    s32 getTypeID() const override;

    static const agl::env::TypeInfo* sTypeInfo;

protected:
    LightRigObj<SpotLight>* alloc_(Model* model) override;
    void release_(Model* model, int index) override;
    void updateObj_(SpotLight* obj, const sead::Matrix34f& mtx, const sead::Color4f& diffuse,
                    const sead::Color4f& specular, const sead::Vector3f& position, f32 length,
                    f32 damp_scale) const override;

private:
    agl::utl::Parameter<sead::Vector3f> mDirection;  // 0x4a8
    agl::utl::Parameter<bool> mIsFollowDir;          // 0x4d0
    agl::utl::Parameter<f32> mAngle;                 // 0x4f0
    agl::utl::Parameter<f32> mAngleDamp;             // 0x510
    agl::utl::Parameter<bool> mIsGlare;              // 0x530
    agl::utl::Parameter<s32> mGlareShape;            // 0x550
    agl::utl::Parameter<f32> mGlareSize;             // 0x570
    agl::utl::Parameter<f32> mGlareDirPower;         // 0x590
    agl::utl::Parameter<f32> mGlareIntensity;        // 0x5b0
    agl::utl::Parameter<f32> mGlareDepthOfs;         // 0x5d0
};
KSYS_CHECK_SIZE_NX150(SpotLightRig, 0x5f0);

extern template class LightRigObj<SpotLight>;

}  // namespace gsys
