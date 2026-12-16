#include "gsys/gsysVfxDrawProcedural.h"

#include <common/aglDrawContext.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglDepthShadow.h"
#include "KingSystem/Graphics/aglShadowPrePass.h"
#include "gsys/gsysGBuffer.h"
#include "gsys/gsysModelRenderCache.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelScene.h"
#include "gsys/gsysModelSceneBuffer.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysModelSceneFx.h"
#include "gsys/gsysModelSceneShadow.h"
#include "gsys/gsysModelUnit.h"
#include "gsys/gsysRenderBufferContext.h"

namespace gsys {

VfxDrawProcedural::~VfxDrawProcedural() {
    mContexts.freeBuffer();
}

sead::SafeString VfxDrawProcedural::getName() const {
    return sead::SafeString("gsys::VfxDrawProcedural");
}

// NON_MATCHING: only the call to ModelUnit::setRenderStateBit differs: the original calls it
// through the generated out-of-module jump stub, while our single-module build calls the function
// directly. Every other instruction is identical.
void VfxDrawProcedural::initialize(sead::Heap* heap, const CreateArg& arg) {
    mStateFlags.set(StateFlag::Enabled);
    mModelScene = arg.mScene;
    mContexts.allocBuffer(mNumViews, heap, 8);

    initializeModelProcedural(6, arg.mScene->getNumViews(), heap);

    setProcedualPassName(0, sead::SafeString("ParticlePass_PreColorCopy"));
    setRenderStateBit(0, 2);
    setProcedualPassPriority(0, 7, 0x1f);

    setProcedualPassName(1, sead::SafeString("ParticlePass_PostColorCopy"));
    setRenderStateBit(1, 2);
    setProcedualPassPriority(1, 7, 0x1e);
    mMaterialInfo[1].mRenderOptionMask |= 0x200;
    mFlags.set(ModelUnit::Flag::Dirty);
    mMaterialInfo[1].mFlags |= 2;

    setProcedualPassName(2, sead::SafeString("ParticlePass_ColorCopyAfter"));
    setRenderStateBit(2, 2);
    setProcedualPassPriority(2, 7, 0x1f);
    mMaterialInfo[2].mRenderOptionMask |= 0x200;
    mFlags.set(ModelUnit::Flag::Dirty);
    mMaterialInfo[2].mFlags |= 2;

    setProcedualPassName(3, sead::SafeString("ParticlePass_ReduceBuffer"));
    setRenderStateBit(3, 2);
    setProcedualPassPriority(3, 7, 0x1f);
    mMaterialInfo[3].mRenderOptionMask |= 0x800;
    mFlags.set(ModelUnit::Flag::Dirty);
    mMaterialInfo[3].mFlags |= 2;

    setProcedualPassName(4, sead::SafeString("ParticlePass_Opa"));
    setRenderStateBit(4, 1);
    setProcedualPassPriority(4, 7, 0x1f);

    setProcedualPassName(5, sead::SafeString("ParticlePass_DepthShadow"));
    setRenderStateBit(5, 1);
    setProcedualPassPriority(5, 7, 0x1f);

    // Only the depth shadow pass draws in every view.
    for (s32 view_index = 0; view_index < mNumViews; ++view_index)
        enableRenderViewOption(5, static_cast<ModelEnum::RenderViewOption>(1), true, view_index);
}

void VfxDrawProcedural::drawProcedural(int index, ModelRenderCache* cache) {
    if (!mStateFlags.isOn(StateFlag::Enabled))
        return;

    agl::DrawContext* draw_context = cache->mDrawContext;
    const s32 view_index = cache->mContext->mViewIndex;
    RenderBufferContext* context = mModelScene->getBuffer().mRenderBufferContext;
    ModelSceneContext* scene_context = mContexts[view_index];

    switch (index) {
    case 0:
        scene_context->drawParticle(draw_context, *context, ParticlePass::Opa,
                                    ParticleShaderType::Normal, 0, cache);
        break;
    case 1:
        scene_context->drawParticle(draw_context, *context, ParticlePass::Xlu,
                                    ParticleShaderType::Normal, 0, cache);
        break;
    case 2:
        // 2 has no enumerator in ParticlePass yet.
        scene_context->drawParticle(draw_context, *context, static_cast<ParticlePass>(2),
                                    ParticleShaderType::Normal, 0, cache);
        break;
    case 3:
        drawReduceBufferPass_(draw_context, context, scene_context, view_index, cache);
        break;
    case 4:
        drawOpaPass_(draw_context, context, scene_context, view_index, cache);
        break;
    case 5:
        drawDepthShadowPass_(draw_context, context, scene_context, view_index, cache);
        break;
    default:
        break;
    }
}

void VfxDrawProcedural::drawReduceBufferPass_(agl::DrawContext* draw_context,
                                              RenderBufferContext* context,
                                              ModelSceneContext* scene_context, int view_index,
                                              ModelRenderCache* cache) const {
    ModelScene* scene = mModelScene;
    const RenderBufferContext::Context& screen_buffer =
        context->getContext(scene_context->mViewIndex);
    // Bit 22 of the per-view render flags selects the reduced quarter buffer pass.
    const bool draw_reduced_quarter =
        (screen_buffer.mRenderFlags & RenderBufferContext::Context::RenderFlag_ReducedQuarter) != 0;

    ModelSceneFx& fx = scene->getFx();
    if (fx.isCloudEnabled() && fx.isCloudDrawReduceBufffer() && !fx.isCloudDrawAllocBufffer())
        fx.drawCloud(draw_context, scene_context);

    if (mPassCallback != nullptr)
        mPassCallback(draw_context, context, scene_context, view_index, cache);

    scene_context->drawParticle(draw_context, *context, ParticlePass::OpaDepth,
                                ParticleShaderType::Normal, 0, cache);

    if (draw_reduced_quarter) {
        ModelSceneBuffer& buffer = scene->getBuffer();
        if (buffer.beginReducedQuarterBuffer(draw_context, scene_context)) {
            scene_context->drawParticle(draw_context, *context, ParticlePass::ReducedQuarter,
                                        ParticleShaderType::Normal, 0, cache);
            buffer.endReducedQuarterBuffer(draw_context, scene_context);
        }
    }
}

void VfxDrawProcedural::drawOpaPass_(agl::DrawContext* draw_context, RenderBufferContext* context,
                                     ModelSceneContext* scene_context, int view_index,
                                     ModelRenderCache* cache) const {
    if (cache->mPassIndex != 1) {
        if (cache->mPassIndex == 3)
            drawOpaPass_ZPrePass_(draw_context, context, scene_context, view_index, cache);
        return;
    }

    // The shadow pre-pass texture is bound by the depth shadow pass; the opa pass replaces it.
    scene_context->popPassTexture(static_cast<ModelRenderContext::PassTextureType>(4));

    // 0xc and 0xd have no enumerators in ParticlePass yet.
    scene_context->drawParticle(draw_context, *context, static_cast<ParticlePass>(0xc),
                                ParticleShaderType::Normal, 0, cache);
    scene_context->drawParticle(draw_context, *context, static_cast<ParticlePass>(0xd),
                                ParticleShaderType::Normal, 0, cache);

    const ModelSceneShadow& shadow = mModelScene->getShadow();
    if (shadow.isShadowPrePassEnabled())
        scene_context->pushPassTexture(static_cast<ModelRenderContext::PassTextureType>(4),
                                       &shadow.mShadowPrePass->getView(view_index).mSampler);
}

void VfxDrawProcedural::drawDepthShadowPass_(agl::DrawContext* draw_context,
                                             RenderBufferContext* context,
                                             ModelSceneContext* scene_context, int view_index,
                                             ModelRenderCache* cache) const {
    const s32 cascade_index = cache->mPassIndex - 9;
    if (static_cast<u32>(cascade_index) > 2)
        return;

    const ModelSceneShadow& shadow = mModelScene->getShadow();
    const ModelSceneShadow::DepthShadowInfo& shadow_info = shadow.mDepthShadowInfo;
    const s32 cascade_num = shadow_info.getCascadeNum();
    const agl::sdw::DepthShadow* depth_shadows = shadow_info.getDepthShadows();
    const agl::sdw::DepthShadow& cascade_shadow = depth_shadows[view_index];
    const agl::sdw::DepthShadow& depth_shadow =
        static_cast<u32>(view_index) < static_cast<u32>(cascade_num) ? cascade_shadow :
                                                                       depth_shadows[0];
    // Bit 8 of the shadow flags is not set anywhere in the decompiled code; when it is set the
    // depth shadow particles are not drawn.
    if ((shadow.mFlags & (1u << 8)) != 0)
        return;

    // 0xc, 0x14 and 0x11 have no enumerators in ParticlePass, and 4 none in PtclAOnlyPassType.
    scene_context->drawParticle_AlphaTestOnly(
        draw_context, depth_shadow.mCascadeDepthRanges[cascade_index],
        depth_shadow.mCascadeDepthRanges[cascade_index + 1], static_cast<ParticlePass>(0xc),
        static_cast<PtclAOnlyPassType>(4), depth_shadow.getUnit(cascade_index).mViewMatrix,
        depth_shadow.getUnit(cascade_index).mProjectionMatrix, nullptr, cascade_index);
    scene_context->drawParticle_AlphaTestOnly(
        draw_context, depth_shadow.mCascadeDepthRanges[cascade_index],
        depth_shadow.mCascadeDepthRanges[cascade_index + 1], static_cast<ParticlePass>(0x14),
        static_cast<PtclAOnlyPassType>(4), depth_shadow.getUnit(cascade_index).mViewMatrix,
        depth_shadow.getUnit(cascade_index).mProjectionMatrix, nullptr, cascade_index);
    scene_context->drawParticle_AlphaTestOnly(
        draw_context, depth_shadow.mCascadeDepthRanges[cascade_index],
        depth_shadow.mCascadeDepthRanges[cascade_index + 1], static_cast<ParticlePass>(0x11),
        static_cast<PtclAOnlyPassType>(4), depth_shadow.getUnit(cascade_index).mViewMatrix,
        depth_shadow.getUnit(cascade_index).mProjectionMatrix, nullptr, cascade_index);
}

void VfxDrawProcedural::drawOpaPass_ZPrePass_(agl::DrawContext* draw_context,
                                              RenderBufferContext* context,
                                              ModelSceneContext* scene_context, int view_index,
                                              ModelRenderCache* cache) const {
    const RenderBufferContext::Context& screen_buffer = context->getContext(view_index);
    if (!screen_buffer.mGBuffer->isRendering()) {
        mModelScene->getBuffer().drawGBufferParticle(draw_context, scene_context,
                                                     *scene_context->mFrameBuffer, true, 0, 0);
        mModelScene->getBuffer().drawGBufferParticleReadDepth(
            draw_context, scene_context, *scene_context->mFrameBuffer, true, 0, 0);
    }

    const ModelRenderContext::View& view = *scene_context->mViews;
    // 0xc and 0xd have no enumerators in ParticlePass, and 3 none in PtclAOnlyPassType.
    scene_context->drawParticle_AlphaTestOnly(
        draw_context, view.mCulling.mNearDistance, view.mCulling.mFarDistance,
        static_cast<ParticlePass>(0xc), static_cast<PtclAOnlyPassType>(3),
        scene_context->mViews[0].mViewMatrix, scene_context->mViews[0].mCulling.mProjectionMatrix,
        &view.mCulling, -1);
    scene_context->drawParticle_AlphaTestOnly(
        draw_context, view.mCulling.mNearDistance, view.mCulling.mFarDistance,
        static_cast<ParticlePass>(0xd), static_cast<PtclAOnlyPassType>(3),
        scene_context->mViews[0].mViewMatrix, scene_context->mViews[0].mCulling.mProjectionMatrix,
        &view.mCulling, -1);
}

}  // namespace gsys
