#include <gsys/gsysModelSceneBuffer.h>

#include <common/aglDrawContext.h>
#include <common/aglRenderBuffer.h>

#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "gsys/gsysGBuffer.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelRenderQueue.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysRenderBufferContext.h"

namespace gsys {

ModelSceneBuffer::CreateArg::CreateArg() : mNumViews(1) {}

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
