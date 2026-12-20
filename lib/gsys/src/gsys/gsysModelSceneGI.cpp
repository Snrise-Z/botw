#include <gsys/gsysModelSceneGI.h>

#include <environment/aglEnvObjMgr.h>
#include <environment/aglLight.h>
#include <lght/aglLocalReflection.h>
#include <lght/aglPlanarReflection.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "gsys/gsysLightProbeMgr.h"
#include "gsys/gsysLightResMgr.h"
#include "gsys/gsysMaskedProjLight.h"
#include "gsys/gsysMaskedSpotLight.h"
#include "gsys/gsysMaskedSpotLightRig.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysORUtil.h"
#include "gsys/gsysPointLight.h"
#include "gsys/gsysPointLightRig.h"
#include "gsys/gsysSpotLight.h"
#include "gsys/gsysSpotLightRig.h"

namespace gsys {

ModelSceneGI::CreateArg::CreateArg()
    : mNumViews(1), mLightMapArg(), mEnvObjMgr(nullptr), mSnapshotObjMgr(nullptr),
      mEnvObjSetMgr(nullptr) {}

// NON_MATCHING: the operations are identical but the code around the three light map
// configuration loops and the create arguments is scheduled differently and the loop bounds are
// widened, the light pre-pass create argument keeps its constructor values in a different order,
// and the buffer of the subsurface scattering contexts is allocated without the zero fill that the
// original sead::Buffer performs. The out-of-line destructor of agl::lght::LightMapMgr::CreateArg
// in the agl library also makes this build call it once, while the original inlines the empty
// destructor.
void ModelSceneGI::initialize(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2) {
    mEnvObjMgr = arg.mEnvObjMgr;
    mSnapshotObjMgr = arg.mSnapshotObjMgr;
    mLightMapIndex.bind(mEnvObjMgr);
    if (mSnapshotObjMgr != nullptr)
        mSnapshotIndex.bind(mSnapshotObjMgr);

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::LightMap)) {
        agl::lght::LightMapMgr::CreateArg light_map_arg;
        light_map_arg.mLightMapCube = mConfig->getLightMapCube();
        light_map_arg.mLightMapSizeSphere = mConfig->getLightMapSizeSphere();
        light_map_arg.mLightMapTotalNum =
            mConfig->getLmMax(0) + mConfig->getLmMax(1) + mConfig->getLmMax(2);
        light_map_arg.mNumViews = arg.mNumViews;

        mLightMapMgr = new (heap) agl::lght::LightMapMgr();
        mLightMapMgr->initialize(mConfig->getEnvObjBufferAllocateArg(), light_map_arg, mEnvObjMgr,
                                 heap);

        agl::lght::LightMap& light_map = mLightMapMgr->mLightMaps[0];
        light_map.pushBack(sead::DynamicCast<agl::env::AmbientLight>(
            mEnvObjMgr->getObject(agl::env::AmbientLight::sTypeInfo->id, 0)));
        light_map.pushBack(sead::DynamicCast<agl::env::DirectionalLight>(
            mEnvObjMgr->getObject(agl::env::DirectionalLight::sTypeInfo->id, 0)));
        light_map.pushBack(sead::DynamicCast<agl::env::DirectionalLight>(
            mEnvObjMgr->getObject(agl::env::DirectionalLight::sTypeInfo->id, 1)));
        light_map.pushBack(sead::DynamicCast<agl::env::HemisphereLight>(
            mEnvObjMgr->getObject(agl::env::HemisphereLight::sTypeInfo->id, 0)));

        s32 index = 0;
        for (s32 i = 0; i < mConfig->getLmMax(0); ++i, ++index) {
            mLightMapMgr->mLightMaps[index].mParamMappingType = 0;
            mLightMapMgr->mLightMaps[index].mFlags |= 4;
        }
        for (s32 i = 0; i < mConfig->getLmMax(1); ++i, ++index) {
            mLightMapMgr->mLightMaps[index].mParamMappingType = 1;
            mLightMapMgr->mLightMaps[index].mFlags |= 4;
        }
        for (s32 i = 0; i < mConfig->getLmMax(2); ++i, ++index) {
            mLightMapMgr->mLightMaps[index].mParamMappingType = 2;
            mLightMapMgr->mLightMaps[index].mFlags |= 4;
        }

        const u32 num_light_maps = mLightMapMgr->mLightMaps.size();
        for (u32 i = 0; i < num_light_maps; ++i) {
            mLightMapMgr->mLightMaps[i].mParamHdrEnable = true;
            mLightMapMgr->mLightMaps[i].mFlags |= 5;
        }

        mLightMapObjs.allocBuffer(0x400, heap);
        mProbeLightMapObjs.allocBuffer(mLightMapObjs.capacity(), heap);
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::LightPrePass)) {
        agl::lght::LightPrePass::CreateArg light_pre_pass_arg;
        light_pre_pass_arg.mPointLightNum =
            mEnvObjMgr->getObjectNum(LightRigObj<PointLight>::sTypeInfo->id);
        light_pre_pass_arg.mSpotLightNum =
            mEnvObjMgr->getObjectNum(LightRigObj<SpotLight>::sTypeInfo->id) +
            mEnvObjMgr->getObjectNum(MaskedSpotLight::sTypeInfo->id);
        light_pre_pass_arg.mProjLightNum = mEnvObjMgr->getObjectNum(MaskedProjLight::sTypeInfo->id);
        light_pre_pass_arg.mViewNum = arg.mNumViews;
        light_pre_pass_arg.mUserLightMgrNum = 1;

        mLightPrePass = new (heap) agl::lght::LightPrePass();
        mLightPrePass->initialize(light_pre_pass_arg, heap);
        mLightPrePass->setAfterDrawCallback(this, &ModelSceneGI::lightPrePassCallback);

        if (mConfig->isLightPrepassTextureHalf())
            mLightPrePassFlags |= LightPrePassFlag_TextureHalf;
        else
            mLightPrePassFlags &= ~LightPrePassFlag_TextureHalf;
    }

    const s32 num_point_light_objs =
        mEnvObjMgr->getObjectNum(LightRigObj<PointLight>::sTypeInfo->id);
    if (num_point_light_objs != 0) {
        mPointLightResMgr = new (heap) LightResMgr<PointLightRig>();
        mPointLightResMgr->mFreeList.allocBuffer(num_point_light_objs, heap);
        mPointLightResMgr->mUsedList.allocBuffer(num_point_light_objs, heap);
        for (s32 i = 0; i != num_point_light_objs; ++i) {
            LightRigObj<PointLight>* obj = sead::DynamicCast<LightRigObj<PointLight>>(
                mEnvObjMgr->getObject(LightRigObj<PointLight>::sTypeInfo->id, i));
            obj->setEditable(false);
            mPointLightResMgr->mFreeList.pushBack(obj);
        }
    }

    const s32 num_spot_light_objs = mEnvObjMgr->getObjectNum(LightRigObj<SpotLight>::sTypeInfo->id);
    if (num_spot_light_objs != 0) {
        mSpotLightResMgr = new (heap) LightResMgr<SpotLightRig>();
        mSpotLightResMgr->mFreeList.allocBuffer(num_spot_light_objs, heap);
        mSpotLightResMgr->mUsedList.allocBuffer(num_spot_light_objs, heap);
        for (s32 i = 0; i != num_spot_light_objs; ++i) {
            LightRigObj<SpotLight>* obj = sead::DynamicCast<LightRigObj<SpotLight>>(
                mEnvObjMgr->getObject(LightRigObj<SpotLight>::sTypeInfo->id, i));
            obj->setEditable(false);
            mSpotLightResMgr->mFreeList.pushBack(obj);
        }
    }

    const s32 num_masked_spot_light_objs =
        mEnvObjMgr->getObjectNum(LightRigObj<MaskedSpotLight>::sTypeInfo->id);
    if (num_masked_spot_light_objs != 0) {
        mMaskedSpotLightResMgr = new (heap) LightResMgr<MaskedSpotLightRig>();
        mMaskedSpotLightResMgr->mFreeList.allocBuffer(num_masked_spot_light_objs, heap);
        mMaskedSpotLightResMgr->mUsedList.allocBuffer(num_masked_spot_light_objs, heap);
        for (s32 i = 0; i != num_masked_spot_light_objs; ++i) {
            LightRigObj<MaskedSpotLight>* obj = sead::DynamicCast<LightRigObj<MaskedSpotLight>>(
                mEnvObjMgr->getObject(LightRigObj<MaskedSpotLight>::sTypeInfo->id, i));
            obj->setEditable(false);
            mMaskedSpotLightResMgr->mFreeList.pushBack(obj);
        }
    }

    const s32 num_masked_spot_lights = mEnvObjMgr->getObjectNum(MaskedSpotLight::sTypeInfo->id);
    for (s32 i = 0; i != num_masked_spot_lights; ++i) {
        MaskedSpotLight* obj = sead::DynamicCast<MaskedSpotLight>(
            mEnvObjMgr->getObject(MaskedSpotLight::sTypeInfo->id, i));
        obj->setLightPrePass(mLightPrePass);
    }
    for (s32 i = 0; i != num_masked_spot_light_objs; ++i) {
        LightRigObj<MaskedSpotLight>* obj = sead::DynamicCast<LightRigObj<MaskedSpotLight>>(
            mEnvObjMgr->getObject(LightRigObj<MaskedSpotLight>::sTypeInfo->id, i));
        obj->setLightPrePass(mLightPrePass);
    }
    const s32 num_masked_proj_lights = mEnvObjMgr->getObjectNum(MaskedProjLight::sTypeInfo->id);
    for (s32 i = 0; i != num_masked_proj_lights; ++i) {
        MaskedProjLight* obj = sead::DynamicCast<MaskedProjLight>(
            mEnvObjMgr->getObject(MaskedProjLight::sTypeInfo->id, i));
        obj->setLightPrePass(mLightPrePass);
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::SSSSS)) {
        mSSSSS = new (heap) agl::lght::SSSSS();
        mSSSSS->initialize(arg.mNumViews, heap);
        mSSSSS->setCallback(this, &ModelSceneGI::sssssCallback);
        mSSSSS->setFlags(agl::lght::SSSSS::Flag_SSSColor);

        mSSSSSContexts.tryAllocBuffer(sead::CoreInfo::getNumCores(), heap);
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::EnvCubeMap)) {
        initializeEnvCubeMap_(arg, heap, heap2);
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::Reflection)) {
        mPlanarReflection = new (heap) agl::lght::PlanarReflection();
        mPlanarReflection->initialize(arg.mNumViews, heap);
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::LightProbe)) {
        mLightProbeMgr = new (heap) LightProbeMgr();
        LightProbeMgr::InitArg light_probe_arg;
        light_probe_arg.mNumViews = arg.mNumViews;
        mLightProbeMgr->initialize(light_probe_arg, heap, heap2);
        mLightProbeMgr->mEnable = true;
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::LocalReflection)) {
        mLocalReflection = new (heap) agl::lght::LocalReflection();
        mLocalReflection->initialize(arg.mNumViews, heap);
    }

    ORUtil::setNodeMetaIcon(this, ORUtil::Icon::Light, heap2);
}

}  // namespace gsys
