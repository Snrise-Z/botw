#include <gsys/gsysModelSceneGI.h>

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <common/aglTextureData.h>
#include <environment/aglEnvObjMgr.h>
#include <environment/aglLight.h>
#include <gfx/seadCamera.h>
#include <gfx/seadViewport.h>
#include <lght/aglLocalLightMapObj.h>
#include <lght/aglLocalReflection.h>
#include <lght/aglPlanarReflection.h>
#include <lght/aglSSII.h>
#include <math/seadBoundBox.h>
#include <math/seadMathCalcCommon.h>
#include <mc/seadCoreInfo.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/gsysLayer3D.h"
#include "gsys/gsysGBuffer.h"
#include "gsys/gsysIModelRigObj.h"
#include "gsys/gsysLightProbeMgr.h"
#include "gsys/gsysLightResMgr.h"
#include "gsys/gsysLightRigObj.h"
#include "gsys/gsysMaskedProjLight.h"
#include "gsys/gsysMaskedSpotLight.h"
#include "gsys/gsysMaskedSpotLightRig.h"
#include "gsys/gsysModel.h"
#include "gsys/gsysModelCubeMapDrawer.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysORUtil.h"
#include "gsys/gsysPointLight.h"
#include "gsys/gsysPointLightRig.h"
#include "gsys/gsysRenderBufferContext.h"
#include "gsys/gsysShaderContext.h"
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

void ModelSceneGI::postRead_() {
    mLightMapIndex.syncNameToIndex();
    mSnapshotIndex.syncNameToIndex();
}

bool ModelSceneGI::isPlanarReflectionEnabled() const {
    if (mPlanarReflection == nullptr)
        return false;
    return mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Reflection);
}

bool ModelSceneGI::isSSIIEnabled() const {
    if (mSSII == nullptr)
        return false;
    return mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSII);
}

void ModelSceneGI::calcViewSSII(const ModelSceneContext& context) {
    if (mSSII == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSII))
        return;

    mSSII->calcView(context.mViewIndex, context.mViews[0].mCulling);
}

void ModelSceneGI::calcViewLightProbe(const ModelSceneContext& context) {
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::LightProbe))
        return;
    if (mLightProbeMgr == nullptr)
        return;
    if (!mLightProbeMgr->mEnable.ref())
        return;

    const sead::Matrix44f proj = context.mLayer->getRenderProjection()->getProjectionMatrix();
    const sead::Matrix34f view = context.mLayer->getRenderCamera()->getMatrix();
    mLightProbeMgr->calcView(context.mViewIndex, proj, view);
}

void ModelSceneGI::calcGPU() {
    if (mSSSSS != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSSSS))
        mSSSSS->calcGPU();
    if (mSSII != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSII))
        mSSII->calcGPU();
    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::LightProbe) &&
        mLightProbeMgr != nullptr && mLightProbeMgr->mEnable.ref())
        mLightProbeMgr->calcGPU();
}

void ModelSceneGI::calcViewGPU(const ModelSceneContext& context) {
    if (mSSSSS != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSSSS))
        mSSSSS->calcViewGPU(context.mViewIndex);
    if (mSSII != nullptr && mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSII))
        mSSII->calcViewGPU(context.mViewIndex);
    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::LightProbe) &&
        mLightProbeMgr != nullptr && mLightProbeMgr->mEnable.ref())
        mLightProbeMgr->calcGPU(context.mViewIndex);
}

void ModelSceneGI::releaseLightPrePass(const ModelSceneContext& context) const {
    if (mLightPrePass == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::LightPrePass))
        return;

    mLightPrePass->release(context.mViewIndex);
}

void ModelSceneGI::releaseSSSSS(const ModelSceneContext& context) const {
    if (mSSSSS == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSSSS))
        return;
    if ((context.mRenderFlags & ModelSceneContext::RenderFlag_SSSSS) == 0)
        return;

    mSSSSS->release(context.mViewIndex);
}

void ModelSceneGI::releasePlanarReflection(const ModelSceneContext& context) const {
    if (mPlanarReflection == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Reflection))
        return;

    mPlanarReflection->release(context.mViewIndex);
}

void ModelSceneGI::drawLightMap(agl::DrawContext* draw_context,
                                const ModelSceneContext& context) const {
    if (mLightMapMgr == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::LightMap))
        return;

    // The probe light map objects are only drawn for the view that renders the background.
    mLightMapMgr->draw(draw_context, context.mViewIndex,
                       (context.mFlags & ModelSceneContext::Flag_DrawBackground) != 0);
    if ((context.mFlags & ModelSceneContext::Flag_DrawBackground) == 0)
        return;
    if (mProbeLightMapObjs.size() < 1)
        return;

    agl::lght::LocalLightMapObj::applyGraphicsContext(draw_context);
    for (const agl::lght::LocalLightMapObj& obj : mProbeLightMapObjs)
        obj.draw(draw_context, *mLightMapMgr, context.mViewIndex);
}

void ModelSceneGI::drawEnvCubeMap(agl::DrawContext* draw_context,
                                  const ModelSceneContext& context) const {
    if (mCubeMapDrawer == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::EnvCubeMap))
        return;

    const sead::LookAtCamera* camera =
        sead::DynamicCast<sead::LookAtCamera>(context.mLayer->getRenderCamera());
    mCubeMapDrawer->draw(draw_context, context.mViewIndex, camera, context.mLayer->mClearColor);
}

// NON_MATCHING: the selection of the half resolution normal buffer is emitted as a branch
// instead of two chained conditional selects, the half resolution depth target is selected with a
// conditional select instead of a branch that shares its address computation with the full
// resolution one, and the three null checks of the textures are folded into one comparison chain
// instead of three separate branches.
void ModelSceneGI::drawLightPrePass(agl::DrawContext* draw_context, ModelSceneContext* context,
                                    const RenderBufferContext& buffer_context) const {
    if (mLightPrePass == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::LightPrePass))
        return;

    const RenderBufferContext::Context& screen_buffer =
        buffer_context.getContext(context->mViewIndex);
    GBuffer* gbuffer = screen_buffer.mGBuffer;

    const agl::TextureData* normal = nullptr;
    const agl::RenderTargetDepth* depth_target = nullptr;
    const agl::TextureData* depth_texture = nullptr;

    // The textures of the half resolution light pre-pass are the half resolution buffers of the
    // view; the ones of the full resolution light pre-pass always use the full resolution ones.
    if ((mLightPrePassFlags & LightPrePassFlag_TextureHalf) != 0) {
        if ((mLightPrePassFlags & LightPrePassFlag_HalfNormal) != 0) {
            if ((gbuffer->mResolutionData[1].mRenderingFlags &
                 (1 << static_cast<s32>(GBuffer::BufferType::Normal))) != 0)
                normal = &gbuffer->mResolutionData[1].mTextures[1].mSampler.getTextureData();
        }
        if ((screen_buffer.mValidFlags & RenderBufferContext::Context::ValidFlag_HalfColor) != 0)
            depth_texture = &screen_buffer.mBufferData[1].mSampler2.getTextureData();
        if ((screen_buffer.mValidFlags & RenderBufferContext::Context::ValidFlag_HalfDepth) != 0)
            depth_target = &screen_buffer.mBufferData[1].mDepth;
    } else {
        depth_target = &screen_buffer.mBufferData[0].mDepth;
    }

    // A buffer that the half resolution pass cannot use falls back to the full resolution one.
    if (normal == nullptr && (gbuffer->mResolutionData[0].mRenderingFlags &
                              (1 << static_cast<s32>(GBuffer::BufferType::Normal))) != 0)
        normal = &gbuffer->mResolutionData[0].mTextures[1].mSampler.getTextureData();

    if (depth_texture == nullptr) {
        if ((screen_buffer.mValidFlags & RenderBufferContext::Context::ValidFlag_FullColor) == 0)
            return;
        depth_texture = &screen_buffer.mBufferData[0].mSampler2.getTextureData();
    }

    if (depth_target == nullptr)
        return;
    if (normal == nullptr)
        return;
    if (depth_texture == nullptr)
        return;

    mLightPrePass->draw(draw_context, context->mViewIndex, *normal, *depth_target, *depth_texture);
    // The models sample the light buffer of the light pre-pass as pass texture 5.
    context->mPassTextures[5] = &mLightPrePass->getContext(context->mViewIndex).mLightBufferSampler;
}

void ModelSceneGI::drawSSSSS(agl::DrawContext* draw_context, ModelSceneContext* context) const {
    if (mSSSSS == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSSSS))
        return;
    if ((context->mRenderFlags & ModelSceneContext::RenderFlag_SSSSS) == 0)
        return;

    mSSSSSContexts[static_cast<s32>(sead::CoreInfo::getCurrentCoreId())] = context;

    mSSSSS->draw(draw_context, context->mViewIndex, *context->ModelRenderContext::mViewport);
    // The models sample the subsurface scattering buffer as pass texture 16.
    context->mPassTextures[16] = &mSSSSS->getSSSBufferSampler(context->mViewIndex);
}

void ModelSceneGI::drawSSII(agl::DrawContext* draw_context, ModelSceneContext* context,
                            const RenderBufferContext& buffer_context,
                            const agl::TextureData& texture) const {
    if (mSSII == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSII))
        return;

    // SSII renders at the resolution of the light buffer the light pre-pass left, in at least one
    // pixel each way.
    u32 width = texture.getWidth();
    if (width <= 1)
        width = 1;
    const f32 w = static_cast<f32>(width);
    const s32 min_height = texture.getMinHeight_();
    u32 height = texture.getHeight();
    if (min_height > static_cast<s32>(height))
        height = static_cast<u32>(min_height);
    const f32 h = static_cast<f32>(height);

    // The light buffer keeps its mip levels as slices of the texture, so the SSII render buffers
    // render into the first two mip levels of the light buffer.
    agl::RenderBuffer render_buffer0(
        sead::Vector2f(w, h), sead::BoundBox2f(sead::Vector2f(0.0f, 0.0f), sead::Vector2f(w, h)));
    agl::RenderTargetColor color0(texture, 0, 0);
    render_buffer0.setRenderTargetColor(0, &color0);

    agl::RenderBuffer render_buffer1(
        sead::Vector2f(w, h), sead::BoundBox2f(sead::Vector2f(0.0f, 0.0f), sead::Vector2f(w, h)));
    agl::RenderTargetColor color1(texture, 0, 1);
    render_buffer1.setRenderTargetColor(0, &color1);

    GBuffer* gbuffer = buffer_context.getContext(context->mViewIndex).mGBuffer;

    // The light buffer keeps one slice per mip level: SSII renders the indirect light in one pass
    // when there is a single slice and in a second pass, into render_buffer1, when there are two.
    if (sead::Mathi::max(texture.getMinSlice_(), static_cast<s32>(texture.getDepth())) == 1) {
        if (mSSII->isReprojectionEnabled()) {
            mSSII->draw(draw_context, context->mViewIndex, render_buffer0,
                        sead::Viewport(0.0f, 0.0f, w, h),
                        gbuffer->mResolutionData[0].mTextures[1].mSampler.getTextureData(),
                        buffer_context.getContext(context->mViewIndex)
                            .mBufferData[0]
                            .mSampler2.getTextureData());
        } else {
            // The shader reads the light buffer, the reflection buffer of the previous frame (pass
            // texture 13), the normal buffer and the depth buffer of the view.
            mSSII->draw(draw_context, context->mViewIndex, render_buffer0,
                        sead::Viewport(0.0f, 0.0f, w, h), texture,
                        context->mPassTextures[13]->getTextureData(),
                        gbuffer->mResolutionData[0].mTextures[1].mSampler.getTextureData(),
                        buffer_context.getContext(context->mViewIndex)
                            .mBufferData[0]
                            .mSampler2.getTextureData());
        }
    } else if (sead::Mathi::max(texture.getMinSlice_(), static_cast<s32>(texture.getDepth())) ==
               2) {
        if (mSSII->isReprojectionEnabled()) {
            mSSII->draw(draw_context, context->mViewIndex, render_buffer0, render_buffer1,
                        sead::Viewport(0.0f, 0.0f, w, h),
                        gbuffer->mResolutionData[0].mTextures[1].mSampler.getTextureData(),
                        buffer_context.getContext(context->mViewIndex)
                            .mBufferData[0]
                            .mSampler2.getTextureData());
        } else {
            mSSII->draw(draw_context, context->mViewIndex, render_buffer0, render_buffer1,
                        sead::Viewport(0.0f, 0.0f, w, h), texture,
                        context->mPassTextures[13]->getTextureData(),
                        gbuffer->mResolutionData[0].mTextures[1].mSampler.getTextureData(),
                        buffer_context.getContext(context->mViewIndex)
                            .mBufferData[0]
                            .mSampler2.getTextureData());
        }
    }
}

void ModelSceneGI::copyForSSIIReprojection(agl::DrawContext* draw_context,
                                           ModelSceneContext* context,
                                           const RenderBufferContext& buffer_context) const {
    if (mSSII == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SSII))
        return;
    if (!mSSII->isReprojectionEnabled())
        return;

    const RenderBufferContext::Context& screen_buffer =
        buffer_context.getContext(context->mViewIndex);

    mSSII->setReprojectionBuffer(draw_context, context->mViewIndex,
                                 screen_buffer.mBufferData[0].mSampler0.getTextureData());
    context->bindDefaultFrameBuffer(draw_context, false);
}

bool ModelSceneGI::isCubeMapReady() const {
    if (mCubeMapDrawer == nullptr)
        return false;
    return mCubeMapDrawer->mReservedUnit != nullptr;
}

agl::env::CubeMapMgr* ModelSceneGI::getCubeMapMgr() {
    if (mCubeMapDrawer == nullptr)
        return nullptr;
    return &mCubeMapDrawer->mCubeMapMgr;
}

LightRigObj<PointLight>* ModelSceneGI::alloc(PointLightRig* rig) {
    if (mPointLightResMgr == nullptr)
        return nullptr;
    return mPointLightResMgr->alloc(rig);
}

void ModelSceneGI::free(PointLightRig* rig, Model* model, int index) {
    if (mPointLightResMgr != nullptr)
        mPointLightResMgr->free(rig, model, index);
}

LightRigObj<SpotLight>* ModelSceneGI::alloc(SpotLightRig* rig) {
    if (mSpotLightResMgr == nullptr)
        return nullptr;
    return mSpotLightResMgr->alloc(rig);
}

void ModelSceneGI::free(SpotLightRig* rig, Model* model, int index) {
    if (mSpotLightResMgr != nullptr)
        mSpotLightResMgr->free(rig, model, index);
}

LightRigObj<MaskedSpotLight>* ModelSceneGI::alloc(MaskedSpotLightRig* rig) {
    return mMaskedSpotLightResMgr->alloc(rig);
}

void ModelSceneGI::free(MaskedSpotLightRig* rig, Model* model, int index) {
    if (mMaskedSpotLightResMgr != nullptr)
        mMaskedSpotLightResMgr->free(rig, model, index);
}

// NON_MATCHING: the loop-bound and loop-header loads are scheduled in a different order and use
// different registers; the same rigs are cast and bound in the same order with the same calls.
void ModelSceneGI::bind(Model* model) {
    const s32 num_point_light_rigs = mEnvObjMgr->getObjectNum(PointLightRig::sTypeInfo->id);
    for (s32 i = 0; i < num_point_light_rigs; ++i) {
        PointLightRig* rig = sead::DynamicCast<PointLightRig>(
            mEnvObjMgr->getObject(PointLightRig::sTypeInfo->id, i));
        rig->bind(model);
    }

    const s32 num_spot_light_rigs = mEnvObjMgr->getObjectNum(SpotLightRig::sTypeInfo->id);
    for (s32 i = 0; i < num_spot_light_rigs; ++i) {
        SpotLightRig* rig =
            sead::DynamicCast<SpotLightRig>(mEnvObjMgr->getObject(SpotLightRig::sTypeInfo->id, i));
        rig->bind(model);
    }

    const s32 num_masked_spot_light_rigs =
        mEnvObjMgr->getObjectNum(MaskedSpotLightRig::sTypeInfo->id);
    for (s32 i = 0; i < num_masked_spot_light_rigs; ++i) {
        MaskedSpotLightRig* rig = sead::DynamicCast<MaskedSpotLightRig>(
            mEnvObjMgr->getObject(MaskedSpotLightRig::sTypeInfo->id, i));
        rig->bind(model);
    }
}

void ModelSceneGI::unbind(Model* model) {
    const s32 num_point_light_rigs = mEnvObjMgr->getObjectNum(PointLightRig::sTypeInfo->id);
    for (s32 i = 0; i < num_point_light_rigs; ++i) {
        for (s32 unit_index = 0; unit_index < model->getUnits().size(); ++unit_index) {
            PointLightRig* rig = sead::DynamicCast<PointLightRig>(
                mEnvObjMgr->getObject(PointLightRig::sTypeInfo->id, i));
            if (mPointLightResMgr != nullptr)
                mPointLightResMgr->free(rig, model, unit_index);
        }
    }

    const s32 num_spot_light_rigs = mEnvObjMgr->getObjectNum(SpotLightRig::sTypeInfo->id);
    for (s32 i = 0; i < num_spot_light_rigs; ++i) {
        for (s32 unit_index = 0; unit_index < model->getUnits().size(); ++unit_index) {
            SpotLightRig* rig = sead::DynamicCast<SpotLightRig>(
                mEnvObjMgr->getObject(SpotLightRig::sTypeInfo->id, i));
            if (mSpotLightResMgr != nullptr)
                mSpotLightResMgr->free(rig, model, unit_index);
        }
    }

    const s32 num_masked_spot_light_rigs =
        mEnvObjMgr->getObjectNum(MaskedSpotLightRig::sTypeInfo->id);
    for (s32 i = 0; i < num_masked_spot_light_rigs; ++i) {
        for (s32 unit_index = 0; unit_index < model->getUnits().size(); ++unit_index) {
            MaskedSpotLightRig* rig = sead::DynamicCast<MaskedSpotLightRig>(
                mEnvObjMgr->getObject(MaskedSpotLightRig::sTypeInfo->id, i));
            if (mMaskedSpotLightResMgr != nullptr)
                mMaskedSpotLightResMgr->free(rig, model, unit_index);
        }
    }
}

void ModelSceneGI::attachHostIO(sead::hostio::Node*) {}

}  // namespace gsys
