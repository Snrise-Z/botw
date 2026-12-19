#include <gsys/gsysShaderContext.h>

#include <environment/aglFog.h>
#include <environment/aglLight.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "gsys/gsysAmbientLightFields.h"
#include "gsys/gsysDirectionalLightFields.h"
#include "gsys/gsysEnvObjSetMgrFields.h"
#include "gsys/gsysHemisphereLightFields.h"
#include "gsys/gsysModelSharedResource.h"

namespace gsys {

namespace {

/// The environment object sets of the manager, which agl::env::EnvObjSetMgr keeps private.
const EnvObjSetMgrFields& getEnvObjSetMgrFields(const agl::env::EnvObjSetMgr* mgr) {
    return *reinterpret_cast<const EnvObjSetMgrFields*>(mgr);
}

}  // namespace

// NON_MATCHING: only codegen differences: the compiler schedules the uniform writes and allocates
// registers differently, so the function is one instruction longer. The values written to the
// environment uniform block are identical.
agl::UniformBlock* ShaderContext::getEnvUBO(const agl::env::EnvObjSetMgr* mgr, int index) const {
    if (index == -1)
        return &ModelSharedResource::instance()->mBlock1;

    EnvUBO* ubo = &mEnvUBOs[index];
    if ((ubo->mFlags & 1) != 0)
        return ubo;

    ubo->mFlags |= 1;

    const agl::env::EnvObjSet* set = getEnvObjSetMgrFields(mgr).mEnvObjSets[index];

    ubo->dcbz(0);

    // Directional light: the per-view direction, the intensity and the diffuse/specular colours.
    {
        agl::env::EnvObj* obj = set->getObject(agl::env::DirectionalLight::sTypeInfo->id, 0);
        const agl::env::DirectionalLight* light =
            sead::DynamicCast<agl::env::DirectionalLight>(obj);
        if (light != nullptr && light->isEnable()) {
            const auto* params = reinterpret_cast<const DirectionalLightFields*>(light);
            const f32 intensity = params->mIntensity.ref();
            const sead::Color4f diffuse = params->mDiffuseColor.ref() * intensity;
            const sead::Color4f specular = params->mSpecularColor.ref() * intensity;
            const sead::Color4f backside = params->mBacksideColor.ref() * intensity;
            (void)backside;

            ubo->setData_(ubo->mGpuAddr, 4, &params->mViewDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0x20, &params->mBacksideDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 5, &intensity, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 6, &diffuse, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 7, &specular, 0, 1);
        } else {
            ubo->setData_(ubo->mGpuAddr, 6, &sead::Color4f::cBlack, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 7, &sead::Color4f::cBlack, 0, 1);
        }
    }

    // The second directional light of the set.
    {
        agl::env::EnvObj* obj = set->getObject(agl::env::DirectionalLight::sTypeInfo->id, 1);
        const agl::env::DirectionalLight* light =
            sead::DynamicCast<agl::env::DirectionalLight>(obj);
        if (light != nullptr && light->isEnable()) {
            const auto* params = reinterpret_cast<const DirectionalLightFields*>(light);
            sead::Color4f diffuse;
            sead::Color4f specular;
            const f32 intensity = params->mIntensity.ref();
            diffuse = params->mDiffuseColor.ref() * intensity;
            specular = params->mSpecularColor.ref() * intensity;
            const sead::Color4f backside = params->mBacksideColor.ref() * intensity;
            (void)backside;

            ubo->setData_(ubo->mGpuAddr, 8, &params->mViewDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0x21, &params->mBacksideDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 9, &diffuse, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0xa, &specular, 0, 1);
        } else {
            ubo->setData_(ubo->mGpuAddr, 9, &sead::Color4f::cBlack, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0xa, &sead::Color4f::cBlack, 0, 1);
        }
    }

    // Ambient light.
    {
        agl::env::EnvObj* obj = set->getObject(agl::env::AmbientLight::sTypeInfo->id, 0);
        const agl::env::AmbientLight* light = sead::DynamicCast<agl::env::AmbientLight>(obj);
        if (light != nullptr && light->isEnable()) {
            const auto* params = reinterpret_cast<const AmbientLightFields*>(light);
            sead::Color4f color;
            color = params->mColor.ref() * params->mIntensity.ref();
            ubo->setData_(ubo->mGpuAddr, 0, &color, 0, 1);
        } else {
            ubo->setData_(ubo->mGpuAddr, 0, &sead::Color4f::cBlack, 0, 1);
        }
    }

    // Hemisphere light: the sky and ground colours, the per-view direction and the light vector.
    {
        agl::env::EnvObj* obj = set->getObject(agl::env::HemisphereLight::sTypeInfo->id, 0);
        const agl::env::HemisphereLight* light = sead::DynamicCast<agl::env::HemisphereLight>(obj);
        if (light != nullptr && light->isEnable()) {
            const auto* params = reinterpret_cast<const HemisphereLightFields*>(light);
            sead::Color4f sky;
            sead::Color4f ground;
            const f32 intensity = params->mIntensity.ref();
            sky = params->mSkyColor.ref() * intensity;
            ground = params->mGroundColor.ref() * intensity;

            ubo->setData_(ubo->mGpuAddr, 1, &sky, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 2, &ground, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 3, &params->mViewDirections[mAreaIndex], 0, 1);
            ubo->setData_(ubo->mGpuAddr, 0x1f, &params->mDirection.ref(), 0, 1);
        } else {
            ubo->setData_(ubo->mGpuAddr, 1, &sead::Color4f::cBlack, 0, 1);
            ubo->setData_(ubo->mGpuAddr, 2, &sead::Color4f::cBlack, 0, 1);
        }
    }

    // The four fog groups are read from the set of the current area, or from the two override sets
    // when the block carries an area override.
    const agl::env::EnvObjSet* set0 = set;
    const agl::env::EnvObjSet* set1 = set;
    f32 blend = 0.0f;
    if (ubo->mAreaOverrideIndex0 != -1 && ubo->mAreaOverrideIndex1 != -1) {
        const auto& fields = getEnvObjSetMgrFields(mgr);
        set0 = fields.mEnvObjSets[ubo->mAreaOverrideIndex0];
        set1 = fields.mEnvObjSets[ubo->mAreaOverrideIndex1];
        blend = ubo->mAreaOverrideBlend;
    }

    setFogUBO(sead::DynamicCast<agl::env::Fog>(set0->getObject(agl::env::Fog::sTypeInfo->id, 0)),
              sead::DynamicCast<agl::env::Fog>(set1->getObject(agl::env::Fog::sTypeInfo->id, 0)),
              ubo, 0xb, blend, 0.0f);

    setFogUBO(sead::DynamicCast<agl::env::Fog>(set0->getObject(agl::env::Fog::sTypeInfo->id, 1)),
              sead::DynamicCast<agl::env::Fog>(set1->getObject(agl::env::Fog::sTypeInfo->id, 1)),
              ubo, 0x10, blend, 0.0f);

    setFogUBO(sead::DynamicCast<agl::env::Fog>(set0->getObject(agl::env::Fog::sTypeInfo->id, 2)),
              sead::DynamicCast<agl::env::Fog>(set1->getObject(agl::env::Fog::sTypeInfo->id, 2)),
              ubo, 0x15, blend, 1.0f);

    setFogUBO(sead::DynamicCast<agl::env::Fog>(set0->getObject(agl::env::Fog::sTypeInfo->id, 3)),
              sead::DynamicCast<agl::env::Fog>(set1->getObject(agl::env::Fog::sTypeInfo->id, 3)),
              ubo, 0x1a, blend, 0.0f);

    // The environment struct is produced by the callback the block was given.
    if (ubo->mEnvStruct != nullptr) {
        CallbackArg arg;
        arg.mArea = mAreaIndex;
        arg.mIndex = index;
        arg.mEnvStruct = ubo->mEnvStruct;
        arg.mEnvObjSetMgr = mgr;
        ubo->mCallback(arg);

        ubo->setDataStruct_(ubo->mGpuAddr, 0x22, ubo->mEnvStruct, 0, 1, ubo->mEnvStructSize);
    }

    const agl::GPUMemAddrBase addr(ubo->mMemAddr,
                                   ubo->mViewStride * ubo->mViewIndex * ubo->mStride);
    addr.flushCPUCache(ubo->mSize);

    return ubo;
}

}  // namespace gsys
