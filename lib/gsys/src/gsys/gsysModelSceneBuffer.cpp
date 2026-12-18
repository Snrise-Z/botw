#include <gsys/gsysModelSceneBuffer.h>

#include <common/aglDrawContext.h>
#include <common/aglRenderBuffer.h>

#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "gsys/gsysGBuffer.h"
#include "gsys/gsysModelNW.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelRenderQueue.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysModelSceneGI.h"
#include "gsys/gsysModelSceneShadow.h"
#include "gsys/gsysOutline.h"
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
    if (!mConfig->isLinearLightingEnable())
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
