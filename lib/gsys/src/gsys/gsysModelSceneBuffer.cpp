#include <gsys/gsysModelSceneBuffer.h>

#include <common/aglDrawContext.h>
#include <common/aglRenderBuffer.h>

#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "KingSystem/Graphics/gsysLayer3D.h"
#include "gsys/gsysGBuffer.h"
#include "gsys/gsysGPUStressAnalyzer.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelRenderQueue.h"
#include "gsys/gsysModelResource.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysModelSceneGI.h"
#include "gsys/gsysModelSceneShadow.h"
#include "gsys/gsysORUtil.h"
#include "gsys/gsysOutline.h"
#include "gsys/gsysParticleMgr.h"
#include "gsys/gsysRenderBufferContext.h"

namespace gsys {

ModelSceneBuffer::CreateArg::CreateArg() : mNumViews(1) {}

ModelSceneBuffer::ModelSceneBuffer()
    : mRenderBufferContext(nullptr),
      mFxaaParamBackup{0, 1, 0.15f, 3.0f, 1.0f, 0.04f, true, 8.0f, 8, 1.0f}, mOutline(nullptr),
      mRenderFlags(0x7e), mFilterAaFlags(0), mGBufferFlags(0x0c) {}

// NON_MATCHING: the same members are destroyed in the same order; the compiler materialises the
// address of the deferred shading model array once and keeps it live across the loop, which needs
// one more saved register than the original (which recomputes the address for freeBuffer()).
ModelSceneBuffer::~ModelSceneBuffer() {
    if (mOutline != nullptr) {
        delete mOutline;
        mOutline = nullptr;
    }

    for (s32 i = 0; i < mDeferredShadingModels.size(); ++i)
        delete mDeferredShadingModels[i];
    mDeferredShadingModels.freeBuffer();

    delete mRenderBufferContext;
}

// NON_MATCHING: the same calls, stores and values are emitted; the compiler only schedules the
// configuration reads that fill the render buffer state differently, picks the temporaries that
// hold the configuration and the render buffer context in a different order, and coalesces the
// stores that fill the anti-alias filter's argument differently.
void ModelSceneBuffer::initialize(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2) {
    mRenderBufferContext = new (heap, 8) RenderBufferContext();
    mRenderBufferContext->initialize(arg.mNumViews, heap, heap2);

    const bool hdr = mConfig->isFeatureEnabled(ModelSceneConfig::Feature::HDR);

    // The colour format of the scene and the formats of its G-Buffer buffers.
    mRenderBufferContext->mColorFormat =
        hdr ? agl::TextureFormat::cTextureFormat_R11_G11_B10_float :
              agl::TextureFormat::cTextureFormat_R10_G10_B10_A2_uNorm;
    mRenderBufferContext->mGBufferAlbedoFormat =
        mConfig->isGBufferAlbedoSrgb() ? agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_SRGB :
                                         agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm;
    mRenderBufferContext->mGBufferNormalFormat =
        mConfig->isGBufferNormal8Bit() ? agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm :
                                         agl::TextureFormat::cTextureFormat_R10_G10_B10_A2_uNorm;
    mRenderBufferContext->mGBufferMaterialIdFormat =
        mConfig->getGBufferMaterialIdFormat() != 0 ?
            agl::TextureFormat::cTextureFormat_R8_G8_uNorm :
            agl::TextureFormat::cTextureFormat_R8_uNorm;

    // The options and formats that select how the buffers are reduced and drawn.
    mRenderBufferContext->mFlags =
        mConfig->isDepthReduce() ?
            (mRenderBufferContext->mFlags | RenderBufferContext::Option_DepthReduce) :
            (mRenderBufferContext->mFlags & ~RenderBufferContext::Option_DepthReduce);
    mRenderBufferContext->mHalfColorFormat =
        mConfig->isIndirectBufferLDR() || !hdr ?
            agl::TextureFormat::cTextureFormat_R10_G10_B10_A2_uNorm :
            agl::TextureFormat::cTextureFormat_R11_G11_B10_float;
    mRenderBufferContext->mFlags = mConfig->isGBufferAlbedoReduceNearest() ?
                                       (mRenderBufferContext->mFlags |
                                        RenderBufferContext::Option_GBufferAlbedoReduceNearest) :
                                       (mRenderBufferContext->mFlags &
                                        ~RenderBufferContext::Option_GBufferAlbedoReduceNearest);
    mRenderBufferContext->mFlags = mConfig->isGBufferNormalReduceNearest() ?
                                       (mRenderBufferContext->mFlags |
                                        RenderBufferContext::Option_GBufferNormalReduceNearest) :
                                       (mRenderBufferContext->mFlags &
                                        ~RenderBufferContext::Option_GBufferNormalReduceNearest);
    mRenderBufferContext->mNLDFormat = mConfig->isNld32Bit() ?
                                           agl::TextureFormat::cTextureFormat_R32_float :
                                           agl::TextureFormat::cTextureFormat_R16_float;
    mRenderBufferContext->mNLDHalfFormat = mConfig->isNldHalf32Bit() ?
                                               agl::TextureFormat::cTextureFormat_R32_float :
                                               agl::TextureFormat::cTextureFormat_R16_float;
    mRenderBufferContext->mReducedBufferFormat =
        mConfig->isReducedBuffer16Bit() ? agl::TextureFormat::cTextureFormat_R16_G16_B16_A16_float :
                                          agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm;
    mRenderBufferContext->mFlags =
        mConfig->isReducedBufferEdgeAdjust() ?
            (mRenderBufferContext->mFlags | RenderBufferContext::Option_ReducedBufferEdgeAdjust) :
            (mRenderBufferContext->mFlags & ~RenderBufferContext::Option_ReducedBufferEdgeAdjust);
    mRenderBufferContext->mReducedBufferEdgeAdjustCoeff =
        mConfig->getReducedBufferEdgeAdjustCoeff();

    mFrameRateControlBuffer.initialize(arg.mNumViews, heap, heap2);

    {
        agl::pfx::FilterAA::InitializeArg filter_aa_arg;
        filter_aa_arg.mContextNum = arg.mNumViews;
        filter_aa_arg.mHistoryBufferSize = 0;
        filter_aa_arg.mHistoryBufferNum = 1;
        filter_aa_arg.mAllocSMAAResourceTextures = mConfig->isInitFilterAaSmaaResTextures();
        mFilterAA.initialize(filter_aa_arg, heap);
    }
    ORUtil::setNodeMetaIcon(&mFilterAA, ORUtil::Icon::AntiAliasing, heap2);

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::OutlineSilhouette)) {
        mOutline = new (heap, 8) Outline();
        mOutline->initialize(arg.mNumViews, heap, Outline::eMode_Silhouette);
    }

    if (mConfig->shouldCreateFeature(ModelSceneConfig::Feature::DeferredShading)) {
        mDeferredShadingModels.allocBuffer(ModelSceneConfig::cNumDeferredShadingModels, heap);

        for (s32 i = 0; i < ModelSceneConfig::cNumDeferredShadingModels; ++i) {
            if (mConfig->getDeferredShadingModelName(i).isEqual(sead::SafeString::cEmptyString))
                continue;

            ModelNW::CreateArg model_arg;
            model_arg.mResModel = ModelResourceMgr::instance()->searchResModel(
                mConfig->getDeferredShadingModelName(i));
            if (model_arg.mResModel == nullptr)
                continue;
            model_arg.mLodLevelNum = arg.mNumViews;
            model_arg.mCreateLocalLightMap = false;
            model_arg.mCreateDynamicEnvInfo = false;

            ModelNW* model = new (heap, 8) ModelNW();
            model->initialize(model_arg, heap);
            // The deferred shading models are drawn in every view, so they are not culled against
            // the view frustum.
            model->resetAttribute(ModelUnit::Attribute::ViewFrustrumCulling);
            mDeferredShadingModels.pushBack(model);
        }
    }

    ORUtil::setNodeMetaIcon(this, ORUtil::Icon::Framebuffer, heap2);
}

// NON_MATCHING: the same instructions and stores are emitted; only the temporaries that hold the
// draw context and the G-Buffer are swapped, because the register allocator assigns them in the
// opposite order.
bool ModelSceneBuffer::bindGBuffer(agl::DrawContext* draw_context,
                                   ModelSceneContext* scene_context) const {
    const RenderBufferContext::Context& context =
        mRenderBufferContext->getContext(scene_context->mViewIndex);

    if ((mGBufferFlags & GBufferFlag_BindDefaultFrameBuffer) != 0) {
        scene_context->bindDefaultFrameBuffer(draw_context, false);
        return false;
    }

    GBuffer* gbuffer = context.mGBuffer;
    if (!gbuffer->begin(draw_context, context.mBufferData[0].mRenderBuffer)) {
        scene_context->bindDefaultFrameBuffer(draw_context, false);
        return false;
    }

    // The buffers that are not rendered at the full resolution are taken from the half resolution
    // set instead.
    scene_context->mPassTextures[8] =
        &gbuffer->mResolutionData[(gbuffer->mResolutionData[0].mRenderingFlags & 0x01) == 0]
             .mTextures[0]
             .mSampler;
    scene_context->mPassTextures[9] =
        &gbuffer->mResolutionData[(gbuffer->mResolutionData[0].mRenderingFlags & 0x02) == 0]
             .mTextures[1]
             .mSampler;
    scene_context->mPassTextures[10] =
        &gbuffer->mResolutionData[(gbuffer->mResolutionData[0].mRenderingFlags & 0x08) == 0]
             .mTextures[3]
             .mSampler;
    scene_context->mPassTextures[11] =
        &gbuffer->mResolutionData[(gbuffer->mResolutionData[0].mRenderingFlags & 0x04) == 0]
             .mTextures[2]
             .mSampler;
    scene_context->mPassTextures[12] =
        &gbuffer->mResolutionData[(gbuffer->mResolutionData[0].mRenderingFlags & 0x10) == 0]
             .mTextures[4]
             .mSampler;
    return true;
}

void ModelSceneBuffer::preCalcView(ModelSceneContext* context) {
    mRenderBufferContext->clear(context->mViewIndex);
}

void ModelSceneBuffer::updateFrame() {
    mFrameRateControlBuffer.updateFrame();
}

// NON_MATCHING: identical operations and control flow; the compiler schedules the loads and
// stores of the saved FXAA parameters in a different order and picks different registers for the
// address of the filter flags.
void ModelSceneBuffer::calc(bool stress, GPUStressAnalyzer* analyzer) {
    if (stress) {
        if ((mFilterAaFlags & FilterAaFlag_StressTestActive) == 0) {
            mFxaaParamBackup.mDetectEdgeQuality = mFilterAA.mFxaaDetectEdgeQuality.ref();
            mFxaaParamBackup.mFetchTextureQuality = mFilterAA.mFxaaFetchTextureQuality.ref();
            mFxaaParamBackup.mSubpixParam = mFilterAA.mSubpixParam.ref();
            mFxaaParamBackup.mMaxSpan = mFilterAA.mMaxSpan.ref();
            mFxaaParamBackup.mSpanMultiply = mFilterAA.mSpanMultiply.ref();
            mFxaaParamBackup.mSpanMinimum = mFilterAA.mSpanMinimum.ref();
            mFxaaParamBackup.mReprojection = mFilterAA.mFxaaReprojection.ref();
            mFxaaParamBackup.mReprojectionMoveLimit = mFilterAA.mFxaaReprojectionMoveLimit.ref();
            mFxaaParamBackup.mDepthMaskFunc = mFilterAA.mDepthMaskFunc.ref();
            mFxaaParamBackup.mDepthMaskReference = mFilterAA.mDepthMaskReference.ref();
            mFilterAaFlags |= FilterAaFlag_StressTestActive;
        }

        // The stress test keeps the scene's FXAA parameters except for the two qualities it
        // replaces with the values that stress the GPU the most.
        mFilterAA.mFxaaDetectEdgeQuality = 2;
        mFilterAA.mFxaaFetchTextureQuality = 6;
        mFilterAA.mSubpixParam = mFxaaParamBackup.mSubpixParam;
        mFilterAA.mMaxSpan = mFxaaParamBackup.mMaxSpan;
        mFilterAA.mSpanMultiply = mFxaaParamBackup.mSpanMultiply;
        mFilterAA.mSpanMinimum = mFxaaParamBackup.mSpanMinimum;
        mFilterAA.mFxaaReprojection = mFxaaParamBackup.mReprojection;
        mFilterAA.mFxaaReprojectionMoveLimit = mFxaaParamBackup.mReprojectionMoveLimit;
        mFilterAA.mDepthMaskFunc = mFxaaParamBackup.mDepthMaskFunc;
        mFilterAA.mDepthMaskReference = mFxaaParamBackup.mDepthMaskReference;
    } else if ((mFilterAaFlags & FilterAaFlag_StressTestActive) != 0 ||
               (analyzer != nullptr && (analyzer->getStatusFlags() & 1) != 0 &&
                analyzer->isFxaaEnabled())) {
        // The stress test is over, so the scene's FXAA parameters are restored. The stress
        // analyzer keeps driving the FXAA strength while it still tests the anti-aliasing.
        mFilterAaFlags &= ~FilterAaFlag_StressTestActive;
        mFilterAA.mFxaaDetectEdgeQuality = mFxaaParamBackup.mDetectEdgeQuality;
        mFilterAA.mFxaaFetchTextureQuality = mFxaaParamBackup.mFetchTextureQuality;
        mFilterAA.mSubpixParam = mFxaaParamBackup.mSubpixParam;
        mFilterAA.mMaxSpan = mFxaaParamBackup.mMaxSpan;
        mFilterAA.mSpanMultiply = mFxaaParamBackup.mSpanMultiply;
        mFilterAA.mSpanMinimum = mFxaaParamBackup.mSpanMinimum;
        mFilterAA.mFxaaReprojection = mFxaaParamBackup.mReprojection;
        mFilterAA.mFxaaReprojectionMoveLimit = mFxaaParamBackup.mReprojectionMoveLimit;
        mFilterAA.mDepthMaskFunc = mFxaaParamBackup.mDepthMaskFunc;
        mFilterAA.mDepthMaskReference = mFxaaParamBackup.mDepthMaskReference;

        if (analyzer != nullptr && (analyzer->getStatusFlags() & 1) != 0 &&
            analyzer->isFxaaEnabled()) {
            mFilterAA.mFxaaStressValue = analyzer->getFxaaValue();
            mFilterAaFlags |= FilterAaFlag_StressTestActive;
        }
    }

    // Linear lighting without HDR needs the filter to convert to gamma space; the HDR pipeline
    // does that itself.
    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::HDR))
        mFilterAA.mLinearLightingEnable = false;
    else
        mFilterAA.mLinearLightingEnable = mConfig->isLinearLightingEnable();
}

void ModelSceneBuffer::calcView(agl::DrawContext* draw_context, ModelSceneContext* scene_context,
                                const agl::RenderBuffer& render_buffer, bool drc,
                                bool debug_clear_color, bool flag,
                                const GPUStressAnalyzer* analyzer) const {
    mFrameRateControlBuffer.update(draw_context, scene_context->mViewIndex, render_buffer,
                                   *scene_context->ModelRenderContext::mViewport);

    if (mFrameRateControlBuffer.getFrame(scene_context->mViewIndex).mState ==
        agl::fctr::FrameRateControlBuffer::State::cState_UseBuffer)
        return;

    Layer3D* layer = scene_context->mLayer;
    const ModelSceneConfig* config = mConfig;
    const u32 hdr = config->isFeatureEnabled(ModelSceneConfig::Feature::HDR);
    u8 display_type = layer->mForcedDisplayType;
    if (display_type == 0xff)
        display_type = layer->mDisplayType;

    u32 stress_bits = 0;
    if (display_type != 0 && (mRenderFlags & RenderFlag_Drc) != 0 &&
        !config->isEnableDrcFilterAa()) {
        // The DRC command buffer path drives the anti-aliasing, so the GPU stress test's FXAA
        // strength is not used.
    } else if (config->isFeatureEnabled(ModelSceneConfig::Feature::FilterAA) &&
               mFilterAA.mEnable.ref() && mFilterAA.mFxaaStressValue > 0.0f) {
        stress_bits = 2;
    }

    u32 flags = (drc ? 4 : 0) | (debug_clear_color ? 8 : 0);
    flags |= hdr;
    flags |= stress_bits;

    // A layer that renders into its own texture draws into that texture's render buffer instead
    // of the scene's viewport.
    const agl::cull::ViewFrustumCulling* culling = &scene_context->mViews[0].mCulling;
    mRenderBufferContext->update(scene_context->mViewIndex, render_buffer,
                                 layer->mHasOwnTexture != 0 ?
                                     sead::Viewport(layer->mLayerTexture.getRenderBuffer()) :
                                     *scene_context->ModelRenderContext::mViewport,
                                 culling, flags, analyzer);

    if (flag) {
        scene_context->mFrameBuffer = &mRenderBufferContext->getContext(scene_context->mViewIndex)
                                           .mBufferData[0]
                                           .mRenderBuffer;
        scene_context->ModelRenderContext::mViewport =
            &mRenderBufferContext->getContext(scene_context->mViewIndex).mBufferData[0].mViewport;
    }
}

void ModelSceneBuffer::drawGBufferParticle(agl::DrawContext* draw_context,
                                           ModelSceneContext* scene_context,
                                           const agl::RenderBuffer& render_buffer,
                                           bool alpha_test_only, u32 color_mask,
                                           [[maybe_unused]] u32 b) const {
    scene_context->popPassTexture(static_cast<ModelRenderContext::PassTextureType>(4));

    if (alpha_test_only) {
        // The alpha-tested particle draws use the frustum and matrices of the first view.
        const ModelRenderContext::View& view = *scene_context->mViews;
        // 0x14 and 0x15 have no enumerators in ParticlePass yet.
        scene_context->drawParticle_AlphaTestOnly(
            draw_context, view.mCulling.mNearDistance, view.mCulling.mFarDistance,
            static_cast<ParticlePass>(0x14), PtclAOnlyPassType::Xlu, view.mViewMatrix,
            view.mCulling.mProjectionMatrix, &view.mCulling, -1);
        scene_context->drawParticle_AlphaTestOnly(
            draw_context, view.mCulling.mNearDistance,
            scene_context->mViews[0].mCulling.mFarDistance, static_cast<ParticlePass>(0x15),
            PtclAOnlyPassType::Xlu, scene_context->mViews[0].mViewMatrix,
            scene_context->mViews[0].mCulling.mProjectionMatrix, &view.mCulling, -1);
        return;
    }

    scene_context->drawParticle(draw_context, *mRenderBufferContext,
                                static_cast<ParticlePass>(0x14), ParticleShaderType::AlphaTest,
                                color_mask, nullptr);
    scene_context->drawParticle(draw_context, *mRenderBufferContext,
                                static_cast<ParticlePass>(0x15), ParticleShaderType::AlphaTest,
                                color_mask, nullptr);
}

void ModelSceneBuffer::drawGBufferParticleReadDepth(agl::DrawContext* draw_context,
                                                    ModelSceneContext* scene_context,
                                                    const agl::RenderBuffer& render_buffer,
                                                    bool alpha_test_only, u32 color_mask,
                                                    [[maybe_unused]] u32 b) const {
    if (alpha_test_only) {
        // The alpha-tested particle draws use the frustum and matrices of the first view.
        const ModelRenderContext::View& view = *scene_context->mViews;
        // 0x11 and 0x12 have no enumerators in ParticlePass yet, and neither has 2 in
        // PtclAOnlyPassType.
        scene_context->drawParticle_AlphaTestOnly(
            draw_context, view.mCulling.mNearDistance, view.mCulling.mFarDistance,
            static_cast<ParticlePass>(0x11), static_cast<PtclAOnlyPassType>(2), view.mViewMatrix,
            view.mCulling.mProjectionMatrix, &view.mCulling, -1);
        scene_context->drawParticle_AlphaTestOnly(
            draw_context, view.mCulling.mNearDistance, view.mCulling.mFarDistance,
            static_cast<ParticlePass>(0x12), static_cast<PtclAOnlyPassType>(2),
            scene_context->mViews[0].mViewMatrix,
            scene_context->mViews[0].mCulling.mProjectionMatrix, &view.mCulling, -1);
        return;
    }

    if (ParticleMgr::instance()->isBatchProcessStreamOutEnabled() &&
        (scene_context->mParticleFlags & 2) != 0)
        ParticleMgr::instance()->BatchCalculationStreamOutEmitter(
            draw_context, scene_context->mParticleDrawArg, 1);

    scene_context->drawParticle(draw_context, *mRenderBufferContext,
                                static_cast<ParticlePass>(0x11), ParticleShaderType::AlphaTest,
                                color_mask, nullptr);
    scene_context->drawParticle(draw_context, *mRenderBufferContext,
                                static_cast<ParticlePass>(0x12), ParticleShaderType::AlphaTest,
                                color_mask, nullptr);
}

bool ModelSceneBuffer::drawZPrePass(agl::DrawContext* draw_context,
                                    ModelSceneContext* scene_context) const {
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::ZPrePass))
        return false;
    if ((scene_context->mFlags & 0x10) == 0)
        return false;

    if (mConfig->isZPrePassSelectable()) {
        // The selectable Z pre-pass only draws the models that were marked as selectable.
        ModelRenderContext::DrawArg arg(
            "Model(ZPrePass/Selectable)",
            scene_context->getRenderQueue(ModelSceneContext::QueueType::Opa),
            sead::BitFlag<u32>(0x400040), static_cast<ModelEnum::ShaderAssignType>(1), 0, 1,
            0xffff);
        arg.mPassIndex = 2;
        arg.mPriority = 3;
        scene_context->draw(draw_context, arg);
        return false;
    }

    ModelRenderContext::DrawArg arg(
        "Model(ZPrePass)", scene_context->getRenderQueue(ModelSceneContext::QueueType::Opa),
        sead::BitFlag<u32>(0x10), static_cast<ModelEnum::ShaderAssignType>(1), 0, 0x21, 0xffff);
    arg.mPassIndex = 3;
    arg.mPriority = 3;
    scene_context->draw(draw_context, arg);
    return true;
}

bool ModelSceneBuffer::isZPrePassEnabled(const ModelSceneContext& context) const {
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::ZPrePass))
        return false;
    return (context.mFlags & 0x10) != 0;
}

void ModelSceneBuffer::drawGBufferOpa(agl::DrawContext* draw_context,
                                      const ModelSceneContext& scene_context) const {
    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context.mViewIndex).mGBuffer;

    ModelRenderContext::DrawArg arg("Model(GBuffer/Opa+AlphaMask)",
                                    scene_context.getRenderQueue(ModelSceneContext::QueueType::Opa),
                                    sead::BitFlag<u32>(0x10),
                                    static_cast<ModelEnum::ShaderAssignType>(2), 0, 0x21, 0xffff);
    arg.mPassIndex = 4;
    arg.mRenderOption = gbuffer->mOpaRenderOption;
    arg.mBlendMask = gbuffer->mOpaBlendMask;
    arg.mPriority = 3;
    scene_context.draw(draw_context, arg);
}

void ModelSceneBuffer::drawGBufferXluSeal(agl::DrawContext* draw_context,
                                          const ModelSceneContext& scene_context) const {
    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context.mViewIndex).mGBuffer;
    gbuffer->bindRenderBuffer(draw_context, GBuffer::Resolution::Full);

    ModelRenderContext::DrawArg arg(
        "Model(GBuffer/XluSeal)", scene_context.getRenderQueue(ModelSceneContext::QueueType::Xlu),
        sead::BitFlag<u32>(0x200), static_cast<ModelEnum::ShaderAssignType>(2), 0, 0x30, 0xffff);
    arg.mPassIndex = 5;
    arg.mRenderOption = gbuffer->mXluRenderOption;
    arg.mBlendMask = gbuffer->mXluBlendMask;
    arg.mPriority = 3;
    scene_context.draw(draw_context, arg);
}

void ModelSceneBuffer::drawGBufferOpaBlend(agl::DrawContext* draw_context,
                                           ModelSceneContext* scene_context) const {
    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context->mViewIndex).mGBuffer;
    const bool opaque_valid = scene_context->isQueueMaskValid(ModelSceneContext::QueueType::Opa,
                                                              sead::BitFlag<u32>(0x20));
    const u32 opa_color_mask = gbuffer->mOpaRenderOption;
    const u32 xlu_color_mask = gbuffer->mXluRenderOption;

    gbuffer->bindRenderBuffer(draw_context, GBuffer::Resolution::Full);
    scene_context->popPassTexture(static_cast<ModelRenderContext::PassTextureType>(4));
    scene_context->drawParticle(draw_context, *mRenderBufferContext,
                                static_cast<ParticlePass>(0x14), ParticleShaderType::AlphaTest,
                                opa_color_mask, nullptr);
    scene_context->drawParticle(draw_context, *mRenderBufferContext,
                                static_cast<ParticlePass>(0x15), ParticleShaderType::AlphaTest,
                                opa_color_mask, nullptr);

    if (opaque_valid) {
        gbuffer->mResolutionData[0].mDepth.expandHiZBuffer(draw_context);
        mRenderBufferContext->updateNLD(draw_context, scene_context->mViewIndex,
                                        (mRenderFlags & RenderFlag_Nld32Bit) != 0 ?
                                            agl::TextureFormat::cTextureFormat_R32_float :
                                            agl::TextureFormat::cTextureFormat_R16_float,
                                        false);
        // 0x13 has no enumerator in PassTextureType yet.
        scene_context->mPassTextures[19] =
            &mRenderBufferContext->getContext(scene_context->mViewIndex).mBufferData[0].mSampler2;

        gbuffer->invalidateGPUWriteCache(draw_context, "Invalidate(OpaBlend)",
                                         GBuffer::Resolution::Full);
        gbuffer->bindRenderBuffer(draw_context, GBuffer::Resolution::Full);

        ModelRenderContext::DrawArg arg(
            "Model(GBuffer/Opa+AlphaMask/Blend)",
            scene_context->getRenderQueue(ModelSceneContext::QueueType::Opa),
            sead::BitFlag<u32>(0x20), static_cast<ModelEnum::ShaderAssignType>(2), 0, 0x21, 0xffff);
        arg.mPassIndex = 6;
        arg.mRenderOption = gbuffer->mOpaRenderOption;
        arg.mBlendMask = gbuffer->mOpaBlendMask;
        scene_context->draw(draw_context, arg);
    }

    scene_context->drawParticle(draw_context, *mRenderBufferContext,
                                static_cast<ParticlePass>(0x16), ParticleShaderType::AlphaTest,
                                xlu_color_mask & 0xfffffff0, nullptr);
}

// NON_MATCHING: the draw argument's pass flag constant is materialised in a different place and
// the mask and argument values are set up in a different order; the same instructions and values
// are emitted otherwise.
void ModelSceneBuffer::drawGBufferXluOpa(agl::DrawContext* draw_context,
                                         const ModelSceneContext& scene_context) const {
    if (!scene_context.isQueueMaskValid(ModelSceneContext::QueueType::Xlu,
                                        sead::BitFlag<u32>(0x40)))
        return;

    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context.mViewIndex).mGBuffer;
    gbuffer->swapRenderTarget();
    gbuffer->bindRenderBuffer(draw_context, GBuffer::Resolution::Full);

    ModelRenderContext::DrawArg arg(
        "Model(GBuffer/XluOpa)", scene_context.getRenderQueue(ModelSceneContext::QueueType::Xlu),
        sead::BitFlag<u32>(0x40), static_cast<ModelEnum::ShaderAssignType>(2), 0, 0x200020, 0xffff);
    arg.mPassIndex = 7;
    arg.mBlendMask = gbuffer->mXluBlendMask;
    arg.mRenderOption = 0xff;
    scene_context.draw(draw_context, arg);

    gbuffer->swapRenderTarget();
}

void ModelSceneBuffer::drawGBufferPreShading(
    agl::DrawContext* draw_context, ModelSceneContext* scene_context,
    [[maybe_unused]] const ModelSceneShadow& shadow) const {
    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context->mViewIndex).mGBuffer;
    gbuffer->bindRenderBuffer(draw_context, GBuffer::Resolution::Half);

    {
        ModelRenderContext::DrawArg arg(
            "Model(Pre Deferred Shading)",
            scene_context->getRenderQueue(ModelSceneContext::QueueType::Xlu),
            sead::BitFlag<u32>(0x1000), static_cast<ModelEnum::ShaderAssignType>(0), 0, 0, 0xffff);
        arg.mRenderOption = gbuffer->mPreShadingColorMask;
        scene_context->draw(draw_context, arg);
    }

    if ((gbuffer->mPreShadingValidMask &
         (1 << static_cast<s32>(GBuffer::PreShadingBufferType::Specular))) != 0) {
        mRenderBufferContext->applyColorTargetTextureData(
            scene_context->mViewIndex,
            gbuffer->mPreShadingTextures[static_cast<s32>(GBuffer::PreShadingBufferType::Specular)]
                .mSampler.getTextureData(),
            true);

        RenderBufferContext::Context& screen_buffer =
            mRenderBufferContext->getContext(scene_context->mViewIndex);
        const agl::RenderBuffer& render_buffer = screen_buffer.mBufferData[1].mRenderBuffer;
        render_buffer.bind(draw_context);
        sead::Viewport viewport(render_buffer);
        viewport.apply(draw_context, render_buffer);
    }
}

void ModelSceneBuffer::endGBufferPreShading(agl::DrawContext* draw_context,
                                            ModelSceneContext* scene_context) const {
    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context->mViewIndex).mGBuffer;

    if ((mGBufferFlags & GBufferFlag_PreShadingDebugTexturePage) != 0)
        gbuffer->entryToDebugTexturePagePreShading(draw_context, scene_context->mViewIndex,
                                                   &mDebugTexturePage);

    gbuffer->endPreShading(draw_context);
}

void ModelSceneBuffer::drawGBufferXlu(agl::DrawContext* draw_context,
                                      ModelSceneContext* scene_context,
                                      [[maybe_unused]] bool a) const {
    if (!scene_context->isQueueMaskValid(ModelSceneContext::QueueType::Xlu,
                                         sead::BitFlag<u32>(0x20)))
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Xlu))
        return;

    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context->mViewIndex).mGBuffer;
    gbuffer->bindRenderBuffer(draw_context, GBuffer::Resolution::Full);

    ModelRenderContext::DrawArg arg(
        "Model(GBuffer/Xlu)", scene_context->getRenderQueue(ModelSceneContext::QueueType::Xlu),
        sead::BitFlag<u32>(0x20), static_cast<ModelEnum::ShaderAssignType>(2), 0, 0, 0xffff);
    arg.mPassIndex = 8;
    arg.mRenderOption = gbuffer->mXluRenderOption;
    arg.mBlendMask = gbuffer->mXluBlendMask;
    scene_context->draw(draw_context, arg);
}

void ModelSceneBuffer::expandGBuffer(agl::DrawContext* draw_context,
                                     ModelSceneContext* scene_context) const {
    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context->mViewIndex).mGBuffer;
    gbuffer->expand(draw_context);

    if ((mGBufferFlags & GBufferFlag_DebugTexturePage) != 0)
        gbuffer->entryToDebugTexturePage(draw_context, scene_context->mViewIndex,
                                         &mDebugTexturePage);

    expandDepthBuffer(draw_context, scene_context);
}

void ModelSceneBuffer::expandDepthBuffer(agl::DrawContext* draw_context,
                                         ModelSceneContext* scene_context) const {
    if (!mConfig->isHizExpandEnable())
        return;

    mRenderBufferContext->release(scene_context->mViewIndex, 0x1801);
    mRenderBufferContext->expandDepthBuffer(draw_context, scene_context->mViewIndex);

    const u32 nld_flags = mRenderBufferContext->getContext(scene_context->mViewIndex).mValidFlags;
    const bool reduced_valid = (nld_flags & RenderBufferContext::Context::ValidFlag_HalfColor) != 0;
    if ((nld_flags & (RenderBufferContext::Context::ValidFlag_FullColor |
                      RenderBufferContext::Context::ValidFlag_HalfColor)) != 0) {
        const s32 index =
            (nld_flags & RenderBufferContext::Context::ValidFlag_FullColor) != 0 ? 0 : 1;
        // 0x13 and 0x14 have no enumerators in PassTextureType yet.
        const agl::TextureSampler* sampler =
            &mRenderBufferContext->getContext(scene_context->mViewIndex)
                 .mBufferData[index]
                 .mSampler2;
        scene_context->mPassTextures[19] = sampler;
        scene_context->mPassTextures[20] = sampler;
    }

    if (reduced_valid)
        scene_context->mPassTextures[20] =
            &mRenderBufferContext->getContext(scene_context->mViewIndex).mBufferData[1].mSampler2;

    scene_context->bindDefaultFrameBuffer(draw_context, false);
}

void ModelSceneBuffer::beginDeferredShading(agl::DrawContext* draw_context,
                                            ModelSceneContext* scene_context) const {
    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context->mViewIndex).mGBuffer;
    gbuffer->beginDeferredShading(draw_context, GBuffer::MaterialIdMask::Red,
                                  agl::TextureCompSel::cTextureCompSel_R);
    scene_context->mFrameBuffer = &gbuffer->mResolutionData[0].mRenderBuffer;
}

bool ModelSceneBuffer::isDeferredShadingValid(const ModelSceneContext& context) const {
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::DeferredShading))
        return false;
    if (mDeferredShadingModels.size() < 1)
        return false;
    return context.isQueueMaskValid(ModelSceneContext::QueueType::Xlu, sead::BitFlag<u32>(0x2000));
}

bool ModelSceneBuffer::isPreDeferredShadingValid(const ModelSceneContext& context) const {
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::DeferredShading))
        return false;
    if (mDeferredShadingModels.size() < 1)
        return false;
    return context.isQueueMaskValid(ModelSceneContext::QueueType::Xlu, sead::BitFlag<u32>(0x1000));
}

void ModelSceneBuffer::drawDeferredShading(agl::DrawContext* draw_context,
                                           ModelSceneContext* scene_context) const {
    scene_context->drawQueue(draw_context, "Model(Deferred Shading)",
                             ModelSceneContext::QueueType::Xlu, sead::BitFlag<u32>(0x2000), 0,
                             static_cast<ModelEnum::ShaderAssignType>(0),
                             ModelSceneContext::ViewProjType::View, 0, 0xffff);
}

void ModelSceneBuffer::endDeferredShading(agl::DrawContext* draw_context,
                                          ModelSceneContext* scene_context) const {
    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context->mViewIndex).mGBuffer;
    gbuffer->endDeferredShading();

    RenderBufferContext::Context& context =
        mRenderBufferContext->getContext(scene_context->mViewIndex);
    scene_context->mFrameBuffer = &context.mBufferData[0].mRenderBuffer;
}

void ModelSceneBuffer::invalidateGBufferPreShading(ModelSceneContext* scene_context,
                                                   [[maybe_unused]] const ModelSceneGI& gi) const {
    GBuffer* gbuffer = mRenderBufferContext->getContext(scene_context->mViewIndex).mGBuffer;

    // These pass texture slots have no enumerators in PassTextureType yet.
    scene_context->popPassTexture(static_cast<ModelRenderContext::PassTextureType>(4));
    gbuffer->invalidatePreShading(GBuffer::PreShadingBufferType::Shadow);
    scene_context->popPassTexture(static_cast<ModelRenderContext::PassTextureType>(0x16));
    gbuffer->invalidatePreShading(GBuffer::PreShadingBufferType::Fog);
    scene_context->popPassTexture(static_cast<ModelRenderContext::PassTextureType>(5));
    gbuffer->invalidatePreShading(GBuffer::PreShadingBufferType::Diffuse);
    scene_context->popPassTexture(static_cast<ModelRenderContext::PassTextureType>(7));
    gbuffer->invalidatePreShading(GBuffer::PreShadingBufferType::Upscale);
    scene_context->popPassTexture(static_cast<ModelRenderContext::PassTextureType>(0x10));
    gbuffer->invalidatePreShading(GBuffer::PreShadingBufferType::Expand);
}

void ModelSceneBuffer::releaseOpa(const ModelSceneContext& scene_context) const {
    mRenderBufferContext->release(scene_context.mViewIndex, 0x2003e);
}

void ModelSceneBuffer::releaseXlu(const ModelSceneContext& scene_context) const {
    mRenderBufferContext->release(scene_context.mViewIndex, 0x607fe);
    mRenderBufferContext->getContext(scene_context.mViewIndex).mGBuffer->invalidate();
}

void ModelSceneBuffer::drawOutline(agl::DrawContext* draw_context,
                                   ModelSceneContext* scene_context) const {
    if (mOutline == nullptr)
        return;
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OutlineSilhouette))
        return;
    if (!scene_context->isQueueMaskValid(ModelSceneContext::QueueType::Opa, sead::BitFlag<u32>(4)))
        return;
    if (!mOutline->isSilhouetteEnabled())
        return;

    RenderBufferContext::Context& context =
        mRenderBufferContext->getContext(scene_context->mViewIndex);
    const sead::BoundBox2f& area = context.mBufferData[0].mRenderBuffer.getPhysicalArea();
    mOutline->setSilhouetteDeptBufferSize(static_cast<s32>(area.getMax().x - area.getMin().x),
                                          static_cast<s32>(area.getMax().y - area.getMin().y),
                                          scene_context->mViewIndex);
    mOutline->beginSilhouetteDepthBuffer(draw_context, scene_context->mViewIndex);

    scene_context->drawQueue(draw_context, "Model(Outline/ZOnly)",
                             ModelSceneContext::QueueType::Opa, sead::BitFlag<u32>(4), 0,
                             static_cast<ModelEnum::ShaderAssignType>(1),
                             ModelSceneContext::ViewProjType::View, 0x22, 0xffff);
    scene_context->bindDefaultFrameBuffer(draw_context, false);
    mOutline->invalidateSilhouetteDepthBuffer(draw_context, scene_context->mViewIndex);

    scene_context->pushPassTexture(
        static_cast<ModelRenderContext::PassTextureType>(0x12),
        mOutline->getSilhouetteDepthBufferSampler(scene_context->mViewIndex));
    scene_context->drawQueue(draw_context, "Model(Outline/Opa+AlphaMask)",
                             ModelSceneContext::QueueType::Opa, sead::BitFlag<u32>(4), 0,
                             static_cast<ModelEnum::ShaderAssignType>(4),
                             ModelSceneContext::ViewProjType::View, 0x220, 0xffff);

    // The original fetches the sampler a second time here and discards the result.
    mOutline->getSilhouetteDepthBufferSampler(scene_context->mViewIndex);
    mOutline->endSilhouetteDepthBuffer(scene_context->mViewIndex);
    scene_context->popPassTexture(static_cast<ModelRenderContext::PassTextureType>(0x12));
}

void ModelSceneBuffer::updateIndirectBuffer(
    agl::DrawContext* draw_context, ModelSceneContext* scene_context,
    [[maybe_unused]] const sead::SafeStringBase<char>& name) const {
    mRenderBufferContext->updateHalfBuffer(draw_context, scene_context->mViewIndex);
    // 0x11 has no enumerator in PassTextureType yet.
    scene_context->mPassTextures[17] =
        &mRenderBufferContext->getContext(scene_context->mViewIndex).mBufferData[1].mSampler0;
    scene_context->bindDefaultFrameBuffer(draw_context, false);
}

bool ModelSceneBuffer::beginReducedBuffer(agl::DrawContext* draw_context,
                                          ModelSceneContext* scene_context, bool a) const {
    return mRenderBufferContext->beginHalfBuffer(draw_context, scene_context->mViewIndex, a & 1);
}

bool ModelSceneBuffer::beginReducedQuarterBuffer(agl::DrawContext* draw_context,
                                                 ModelSceneContext* scene_context) const {
    return mRenderBufferContext->beginQuarterBuffer(draw_context, scene_context->mViewIndex);
}

void ModelSceneBuffer::endReducedQuarterBuffer(agl::DrawContext* draw_context,
                                               ModelSceneContext* scene_context) const {
    mRenderBufferContext->endQuarterBuffer(draw_context, scene_context->mViewIndex);
}

void ModelSceneBuffer::endReducedBuffer(agl::DrawContext* draw_context,
                                        ModelSceneContext* scene_context) const {
    mRenderBufferContext->endHalfBuffer(draw_context, scene_context->mViewIndex);
}

const agl::TextureData* ModelSceneBuffer::selectBloomDepth(int view_index) const {
    const RenderBufferContext::Context& context = mRenderBufferContext->getContext(view_index);
    const agl::TextureData* result = &context.mBufferData[0].mSampler1.getTextureData();
    if ((mRenderFlags & RenderFlag_BloomCorrectDepth) == 0)
        return result;

    if ((context.mValidFlags & RenderBufferContext::Context::ValidFlag_HalfColor) != 0)
        return &context.mBufferData[1].mSampler2.getTextureData();
    if ((context.mValidFlags & RenderBufferContext::Context::ValidFlag_FullColor) != 0)
        return &context.mBufferData[0].mSampler2.getTextureData();
    if ((context.mValidFlags & RenderBufferContext::Context::ValidFlag_HalfDepth) != 0)
        result = &context.mBufferData[1].mSampler1.getTextureData();
    return result;
}

void ModelSceneBuffer::drawDebug(agl::DrawContext*, const ModelSceneContext&) const {}

void ModelSceneBuffer::attachHostIO(sead::hostio::Node*) {}

}  // namespace gsys
