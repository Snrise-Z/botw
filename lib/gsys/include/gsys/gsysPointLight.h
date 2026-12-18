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

// TODO: this class has not been decompiled yet. Its interface is declared here so that
// gsys::PointLight has the correct vtable layout; the members that gsys::PointLight uses are
// declared as well.
class PointLight : public EnvObj {
public:
    PointLight();
    ~PointLight() override;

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

public:
    agl::utl::Parameter<sead::Color4f> mDiffuseColor;   // 0x110
    agl::utl::Parameter<sead::Color4f> mSpecularColor;  // 0x138
    agl::utl::Parameter<sead::Vector3f> mPosition;      // 0x160
    agl::utl::Parameter<f32> mRadius;                   // 0x188
    agl::utl::Parameter<f32> mIntensity;                // 0x1a8
    agl::utl::Parameter<f32> mDampParam;                // 0x1c8
    u8 _1e8[0x10];                                      // 0x1e8
};
KSYS_CHECK_SIZE_NX150(PointLight, 0x1f8);

}  // namespace agl::env

#include "gsys/gsysLightRig.h"

namespace gsys {

class PointLight : public agl::env::PointLight {
public:
    PointLight();
    ~PointLight() override;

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

extern template class LightRigObj<PointLight>;

}  // namespace gsys
