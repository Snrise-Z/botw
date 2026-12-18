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

}  // namespace gsys
