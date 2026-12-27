#include "gsys/gsysModelScene.h"

#include <common/aglDrawContext.h>
#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <effect/aglFxDecalDrawer.h>
#include <effect/aglFxRadialBlur.h>
#include <environment/aglFog.h>
#include <mc/seadCoreInfo.h>
#include <mc/seadWorkerMgr.h>
#include <pfx/aglpfxHDRCompose.h>
#include <postfx/aglBloom.h>
#include <prim/seadMemUtil.h>
#include <prim/seadScopedLock.h>

#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/aglLightMapMgr.h"
#include "KingSystem/Graphics/aglLightPrePass.h"
#include "KingSystem/Graphics/gsysLayer3D.h"
#include "gsys/gsysApplicationPackage.h"
#include "gsys/gsysGBuffer.h"
#include "gsys/gsysGPUStressAnalyzer.h"
#include "gsys/gsysModelCubeMapDrawer.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelRenderCache.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneDebug.h"
#include "gsys/gsysModelSceneFx.h"
#include "gsys/gsysModelSceneGI.h"
#include "gsys/gsysModelScenePfx.h"
#include "gsys/gsysModelSceneShadow.h"
#include "gsys/gsysParticleConfig.h"
#include "gsys/gsysParticleDrawArg.h"
#include "gsys/gsysParticleMgr.h"
#include "gsys/gsysParticleScene.h"
#include "gsys/gsysRenderBufferContext.h"
#include "gsys/gsysShaderContext.h"
#include "gsys/gsysSnapshotTextureMgr.h"

namespace gsys {

// The default samplers used when no texture has been pushed for a pass. The game looks this up
// through a global pointer; the first five entries of the table are reserved.
extern const agl::TextureSampler* const* sDefaultPassTextureSamplers;

ModelScene::CreateArg::CreateArg()
    : mNumViews(1), mName(sead::SafeString::cEmptyString), mPassCallback(nullptr), mAllocateArg() {}

ModelScene::Job::~Job() = default;

// NON_MATCHING: the scene pointer and the analyzer candidate are kept in different registers, and
// the compiler shares one sequence for the buffer calculation call instead of duplicating the tail
// on each path: the branches that leave the analyzer unset jump to a common instruction that
// clears it. The operations and the control flow are identical (376 vs 400 bytes).
void ModelScene::Job::invoke() {
    switch (mType) {
    case 0:
        mScene->invokeCalcRenderView_(mArg1, mArg2);
        break;
    case 1:
        mScene->invokeCalcDrawBackGroundView_(mArg1, mArg2);
        break;
    case 2: {
        ModelScene* const scene = mScene;
        const bool recalc_buffers = (scene->mRenderFlags & 8) != 0;

        GPUStressAnalyzer* analyzer = nullptr;
        GPUStressAnalyzer* const stress_analyzer = scene->mGPUStressAnalyzer;
        if (stress_analyzer != nullptr && (stress_analyzer->getStatusFlags() & 1) != 0 &&
            scene->mConfig->isGpuStressAnalyzerEnabled()) {
            if (!scene->mGI.isCubeMapReady()) {
                if (scene->mDebug == nullptr || scene->mDebug->getVisualizeMask() == 0)
                    analyzer = stress_analyzer;
            }
        }

        scene->mBuffer.calc(recalc_buffers, analyzer);
        break;
    }
    case 3:
        mScene->invokeCalcWorld_(mArg1);
        break;
    case 4:
        switch (mArg1) {
        case 0:
            mScene->mPfx.calcGPUDrawBackGround();
            break;
        case 1:
            mScene->mGI.calcGPUDrawBackGround();
            break;
        }
        break;
    case 5:
        switch (mArg1) {
        case 0:
            mScene->mGI.calcGPU();
            break;
        case 1:
            if (mScene->mSnapshotTextureMgr != nullptr &&
                mScene->mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SnapShot))
                mScene->mSnapshotTextureMgr->updateGPU();
            break;
        case 2:
            mScene->mPfx.calcGPU();
            break;
        case 3:
            mScene->mFx.calcGPU();
            break;
        }
        break;
    }
}

void ModelScene::planerReflectionCallback(
    const agl::lght::PlanarReflection::CallbackArg& arg) const {
    const auto& context = mViews[arg.mViewIndex];
    context.drawQueue(arg.mDrawContext, "Model(Reflection/Opa+AlphaMask)",
                      ModelSceneContext::QueueType::Opa, sead::BitFlag<u32>(0x8000000), 0,
                      ModelEnum::ShaderAssignType::Reflection,
                      ModelSceneContext::ViewProjType::ViewProj, 0, 0xffff);
    context.drawQueue(arg.mDrawContext, "Model(Reflection/Xlu)", ModelSceneContext::QueueType::Xlu,
                      sead::BitFlag<u32>(0x8000000), 0, ModelEnum::ShaderAssignType::Reflection,
                      ModelSceneContext::ViewProjType::ViewProj, 0, 0xffff);
}

// NON_MATCHING: the shared return for a nonzero view or a missing cube map drawer is laid out
// before the drawer check instead of after the tail call to the cube map's shader context.
void ModelScene::setEnvStruct(int view, int index, void* data, unsigned long size) {
    mViews[view].mShaderContext->setEnvStruct(index, data, size);
    if (view == 0 && mGI.mCubeMapDrawer)
        mGI.mCubeMapDrawer->mRenderContext.mShaderContext->setEnvStruct(index, data, size);
}

s32 ModelScene::add_(Layer3D* layer) {
    auto lock = sead::makeScopedLock(mLayerListCS);
    int index = 0;
    for (auto& view : mViews) {
        if (view.mLayer == layer)
            return index;
        ++index;
    }

    index = 0;
    for (auto& view : mViews) {
        if (!view.mLayer) {
            view.mLayer = layer;
            return index;
        }
        ++index;
    }
    return -1;
}

void ModelScene::remove_(Layer3D* layer) {
    auto lock = sead::makeScopedLock(mLayerListCS);
    for (auto& view : mViews) {
        if (view.mLayer == layer) {
            view.mLayer = nullptr;
            break;
        }
    }
}

bool ModelScene::isBoundLayer_() {
    auto lock = sead::makeScopedLock(mLayerListCS);
    for (const auto& view : mViews) {
        const auto* layer = view.mLayer;
        if (!layer || !layer->mDisplayMask)
            continue;
        if (!(layer->mRenderFlags & 0x20) || !layer->mOverlayTexture)
            return true;
    }
    return (mStateFlags & 0x20) != 0;
}

bool ModelScene::isSnapshotMgrEnabled() const {
    return mOcclusionQueryDrawer != nullptr &&
           mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OcclusionQeuery);
}

void ModelScene::skipDraw() {
    mJobQueue.changeRequestFlag(true, true, false);
}

void ModelScene::bindEnv_() {
    ModelMgr::instance()->rebindModelScene(this);
}

void ModelScene::calcModel_(sead::WorkerMgr* worker) {
    calc(worker, 2, 1, 0);
    mJobQueue.updateModel((mRenderFlags & 0xc0) != 0xc0, worker);
}

void ModelScene::calcModelUnit_(sead::WorkerMgr* worker) {
    mJobQueue.updateModelUnit(worker);
}

void ModelScene::sortQueue_(sead::WorkerMgr* worker) {
    mJobQueue.preSort(worker);
    mShadow.calc(worker);
}

void ModelScene::calcWorld_(sead::WorkerMgr* worker) {
    // One job for each step of invokeCalcWorld_.
    calc(worker, 3, 7, 0);
}

void ModelScene::calcRenderView_(sead::WorkerMgr* worker) {
    // One job for each step of invokeCalcRenderView_, for every view that is drawn.
    calc(worker, 0, 12, 0);
}

void ModelScene::calcDrawBackGround_(sead::WorkerMgr* worker) {
    calc(worker, 4, 3, 0);
    calc(worker, 1, 4, 3);
}

void ModelScene::calcGPU_(sead::WorkerMgr* worker) {
    calc(worker, 5, 7, 0);
    if (mPassCallback != nullptr)
        mPassCallback->calcModelSceneGPU(this);
}

void ModelScene::invokeCalcDrawBackGroundView_(s32 index, s32 view) {
    ModelSceneContext& context = mViews[view];

    switch (index) {
    case 0:
        mGI.calcGPUDrawBackGround(&context);
        break;
    case 1:
        mShadow.calcGPUDrawBackGround(&context);
        break;
    case 2:
        mPfx.calcGPUDrawBackGround(&context);
        break;
    case 3: {
        if (mDebug == nullptr)
            break;

        ModelSceneContext& debug_context = mViews[mDebug->mDebugViewIndex];
        agl::lyr::Layer* layer = debug_context.mLayer;
        sead::Camera* camera = nullptr;
        if (layer != nullptr) {
            // Some layers are drawn with their render camera even when a debug camera is set up.
            if ((mShadow.mFlags & 8) != 0)
                camera = layer->mRenderCamera != nullptr ? layer->mRenderCamera :
                                                           &agl::lyr::Layer::sDefaultCamera;
            else
                camera = layer->getRenderCamera();
        }
        mDebug->calcGPU(&context, camera);
        break;
    }
    }
}

// NON_MATCHING: only block placement and the duplicated tail sequences differ: the original lays
// the GPU stress analyzer check out at the end of the function, duplicates the load and the test
// of the light pre-pass flags on the path that leaves them unchanged and sets the arguments of the
// post effect calculation up in both branches of the linear lighting test, while this build places
// the analyzer check inline, shares the flag load and sets the arguments up once (540 vs 588
// bytes). The conditions, the calls and the values that are stored are the same.
void ModelScene::invokeCalcWorld_(s32 index) {
    switch (index) {
    case 0:
        mEnvObjMgr.update();
        mFx.calcOccludedEffect(mParticleScene);
        break;
    case 1:
        mFx.calcDecal();
        break;
    case 2:
        mFx.calc(mParticleScene);
        break;
    case 3:
        mGI.calcLightPrePass(mParticleScene);
        break;
    case 4: {
        if (mGI.isLightPrePassEnabled()) {
            // The light pre-pass textures are half resolution when the scene configuration asks
            // for it or while the GPU stress analyzer stresses the light pre-pass of the scene.
            bool half = mConfig->isLightPrepassTextureHalf();
            if (mGPUStressAnalyzer != nullptr && (mGPUStressAnalyzer->getStatusFlags() & 1) != 0 &&
                mConfig->isGpuStressAnalyzerEnabled()) {
                if (!mGI.isCubeMapReady() &&
                    (mDebug == nullptr || mDebug->getVisualizeMask() == 0)) {
                    // The analyzer only switches the light pre-pass to half resolution while it
                    // is still running.
                    if ((mGPUStressAnalyzer->getStatusFlags() & 1) != 0 &&
                        (half || mGPUStressAnalyzer->isLppEnabled()))
                        half = true;
                }
            }

            if (half)
                mGI.mLightPrePassFlags |= ModelSceneGI::LightPrePassFlag_TextureHalf;
            else
                mGI.mLightPrePassFlags &= ~ModelSceneGI::LightPrePassFlag_TextureHalf;
        }

        mGI.calcWorld();
        break;
    }
    case 5:
        // The particles are linearised when linear lighting is on, unless the buffers are
        // recalculated, or once the scene has flagged them as linearised.
        mPfx.calc(mGI, mFadeValue,
                  (mConfig->isLinearLightingEnable() && (mRenderFlags & 0x10) == 0) ||
                      (mStateFlags & 0x10) != 0);
        break;
    case 6:
        if (mOcclusionQueryDrawer != nullptr &&
            mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OcclusionQeuery))
            mOcclusionQueryDrawer->calc();
        break;
    }
}

void ModelScene::invokeCalcRenderView_(s32 index, s32 view) {
    ModelSceneContext& context = mViews[view];

    switch (index) {
    case 0:
        mEnvObjMgr.updateView(context.mViews[0].mViewMatrix,
                              context.mViews[0].mCulling.mProjectionMatrix, context.mViewIndex);
        mFx.calcViewOccludedEffect(context);
        break;
    case 1:
        mShadow.calcView(&context);
        break;
    case 2:
        mShadow.calcViewMaskedLightShadow(&context);
        mGI.calcViewLightPrePass(context);
        break;
    case 3: {
        ParticleMgr* const particle_mgr = ParticleMgr::instance();
        const s32* const groups = context.mParticleDrawArg->mParticleGroupList;
        const s32 count = context.mParticleDrawArg->mParticleGroupCount;

        // The reduced buffer pass draws particles when the scene has particles for its depth or
        // quarter resolution pass, a translucent queue entry or a cloud.
        bool draw_reduced_buffer = false;
        if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::ReducedBuffer)) {
            draw_reduced_buffer =
                particle_mgr->isNeedDraw(groups, count,
                                         1u << static_cast<s32>(ParticlePass::OpaDepth)) ||
                particle_mgr->isNeedDraw(groups, count,
                                         1u << static_cast<s32>(ParticlePass::ReducedQuarter)) ||
                context.isQueueMaskValid(ModelSceneContext::QueueType::Xlu,
                                         sead::BitFlag<u32>(4)) ||
                mFx.isCloudEnabled();
        }

        // The indirect pass draws a local reflection, the radial blur, the particles or the
        // queued models of the scene.
        bool draw_indirect = false;
        if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::XluIndirect)) {
            draw_indirect =
                mGI.isLocalReflectionEnabled() ||
                (mFx.mRadialBlur != nullptr &&
                 (mFx.mRadialBlur->mSharedData.mUsedNum > 0 ||
                  ((1u << view) & mFx.mRadialBlur->mSharedData.mFlags) != 0)) ||
                particle_mgr->isEnableDrawInfo(groups, count, ParticleDrawInfo_Particles) ||
                context.isQueueMaskValid(ModelSceneContext::QueueType::Opa,
                                         sead::BitFlag<u32>(8)) ||
                context.isQueueMaskValid(ModelSceneContext::QueueType::Xlu, sead::BitFlag<u32>(1));
        }

        // The quarter resolution buffer pass has nothing to draw unless the scene's reduced
        // buffer is enabled and has particles for that pass.
        const bool no_reduced_quarter_particles =
            !mConfig->isFeatureEnabled(ModelSceneConfig::Feature::ReducedBuffer) ||
            !particle_mgr->isNeedDraw(groups, count,
                                      1u << static_cast<s32>(ParticlePass::ReducedQuarter));

        // The water pass draws particles or the queued models of the water queues.
        bool draw_water = false;
        if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::XluWater)) {
            // 3 has no enumerator in ParticlePass yet.
            const auto normal_modify_pass = static_cast<ParticlePass>(3);
            draw_water = particle_mgr->isNeedDraw(groups, count,
                                                  1u << static_cast<s32>(normal_modify_pass)) ||
                         particle_mgr->isNeedDraw(groups, count,
                                                  1u << static_cast<s32>(ParticlePass::Water)) ||
                         context.isQueueMaskValid(ModelSceneContext::QueueType::Opa,
                                                  sead::BitFlag<u32>(0x100)) ||
                         context.isQueueMaskValid(ModelSceneContext::QueueType::Xlu,
                                                  sead::BitFlag<u32>(0x400));
        }

        // The option flags of the scene force the per-view render flags of the passes on (the
        // first bit of a pair) or off (the second one).
        const u32 indirect_flag =
            ((mOptionFlags & 4) != 0 || (draw_indirect && (mOptionFlags & 8) == 0)) ?
                RenderBufferContext::Context::RenderFlag_Indirect :
                0;
        // Bit 12 of the screen buffer's render flags has no enumerator yet.
        const u32 reduced_buffer_flag =
            ((mOptionFlags & 0x40) != 0 || (draw_reduced_buffer && (mOptionFlags & 0x80) == 0)) ?
                RenderBufferContext::Context::RenderFlag_ReducedBuffer | (1u << 12) :
                0;
        const u32 reduced_quarter_flag =
            ((mOptionFlags & 0x100) != 0 ||
             (!no_reduced_quarter_particles && (mOptionFlags & 0x200) == 0)) ?
                RenderBufferContext::Context::RenderFlag_ReducedQuarter :
                0;
        const u32 water_flag =
            ((mOptionFlags & 0x10) != 0 || (draw_water && (mOptionFlags & 0x20) == 0)) ?
                RenderBufferContext::Context::RenderFlag_Water :
                0;

        const u32 pass_texture_bit =
            mJobQueue.mergePassTextureBit(context.mRenderViewIndex) | mPassTextureBit;
        context.mRenderFlags = (mOptionFlags & 0x8000) == 0 ? pass_texture_bit : ~0u;

        mBuffer.mRenderBufferContext->getContext(context.mViewIndex).mRenderFlags =
            calcRenderFlags_(context) | indirect_flag | reduced_buffer_flag | reduced_quarter_flag |
            water_flag;

        if (mPassCallback != nullptr)
            mPassCallback->calcModelSceneCalcRenderView(1, this, &context);
        break;
    }
    case 4:
        setParticleDrawArg_(context.mViewIndex);
        break;
    case 5:
        if (mOcclusionQueryDrawer != nullptr &&
            mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OcclusionQeuery))
            mOcclusionQueryDrawer->calcView(context.mViewIndex, context.mViews[0].mViewMatrix,
                                            context.mViews[0].mCulling.mProjectionMatrix);
        break;
    case 6:
        mFx.calcView(context);
        break;
    case 7:
        mGI.calcView(context);
        break;
    case 8:
        mGI.calcViewLightProbe(context);
        mGI.calcViewSSII(context);
        break;
    case 9:
        calcCameraAreaEnv_(&context);
        break;
    case 10:
        mGI.calcViewLocalReflection(&context);
        break;
    case 11:
        mPfx.calcView(context, isBoundLayer());
        break;
    }
}

// NON_MATCHING: only the register allocation and the inverted conditions of several conditional
// selects differ; the operations are identical (504 vs 512 bytes).
u32 ModelScene::calcRenderFlags_(const ModelSceneContext& context) const {
    // The flags are assembled from the buffer options of the configuration and the render flags
    // of the context's screen buffer.
    u32 flags = mConfig->isNldEnable();
    flags |= (context.mRenderFlags >> 7) & 2;
    flags |= (context.mRenderFlags >> 6) & 0x10;
    flags |= (context.mRenderFlags >> 7) & 4;
    flags |= (context.mRenderFlags >> 7) & 0x20;
    if (mConfig->isGBufferDepth())
        flags |= 8;

    u32 result = flags | ((context.mRenderFlags >> 19) & 1);

    if (mGI.isLightPrePassEnabled()) {
        if ((mGI.mLightPrePassFlags & ModelSceneGI::LightPrePassFlag_TextureHalf) == 0) {
            result = flags | 5;
        } else {
            u32 gbuffer = 4;
            if ((mFeatureFlags & 2) != 0 && !mConfig->isGBufferNormalDisableReduce())
                gbuffer = 0x20000;
            result = (result | gbuffer) | 0x1800;
        }
    }

    if (mGI.isSSIIEnabled())
        result |= 1;
    if (mGI.isLocalReflectionEnabled())
        result |= 0x800;

    if (mShadow.mShadowMask != nullptr &&
        mShadow.mConfig->isFeatureEnabled(ModelSceneConfig::Feature::ShadowMask)) {
        const u32 mask_flags = mShadow.mShadowMask->getFlags();
        if ((mask_flags & 1) != 0) {
            const u32 bits = (mask_flags << 11) & 0x1000;
            if ((mask_flags & 6) != 2)
                result = result | bits | 1;
            else
                result = result | bits | 0x800;
        }
    }

    if (mShadow.isShadowPrePassEnabled() && mShadow.mShadowPrePass->getResolutionMode() == 1)
        result |= 0x1000;

    if (mFx.isDecalEnabled()) {
        if (mFx.mDecalDrawer->getResolutionMode() == agl::fx::DecalDrawer::cResolutionMode_Half)
            result |= 0x1800;
        else
            result |= 1;
    }

    if (mShadow.isSSAOEnabled())
        result |= 0x1800;
    if (mConfig->isReducedBufferEdgeAdjustBake())
        result |= mConfig->isReducedBufferBlurAdjustBake() ? 0x6800 : 0x2800;

    if ((mOptionFlags & 1) != 0)
        result |= 0x3f;
    if ((mOptionFlags & 2) != 0)
        result &= ~0x3e;
    if ((mOptionFlags & 0x20000) != 0)
        result |= 0x2800;

    return result;
}

void ModelScene::calcViewGPU(s32 view) {
    ModelSceneContext& context = mViews[view];
    if (!context.isDrawEnabled())
        return;

    for (ModelSceneComponent& component : mComponents)
        component.calcViewGPU(context);

    context.calcGPU((mFlags & 4) != 0);

    if (mPassCallback != nullptr)
        mPassCallback->calcModelSceneViewGPU(&context, this);
}

// NON_MATCHING: only the block layout and register allocation differ. The compiler duplicates the
// null check of the debug visualisation data into the branch that leaves the Hi-Z expansion
// disabled instead of joining both branches first. The operations and the control flow are
// identical (340 vs 336 bytes).
void ModelScene::calcView(agl::DrawContext* draw_context, s32 view,
                          const agl::RenderBuffer& render_buffer, bool param) {
    ModelSceneContext& context = mViews[view];
    if ((context.mFlags & 2) == 0)
        return;

    // A view only expands the Hi-Z buffer for the deferred shading format when linear lighting is
    // enabled.
    const bool expand_hiz = render_buffer.getRenderTargetColor(0)->getTextureFormat() ==
                                agl::TextureFormat::cTextureFormat_R8_G8_B8_A8_uNorm &&
                            mConfig->isLinearLightingEnable() && (mRenderFlags & 0x10) == 0;

    const bool debug_clear_color =
        mDebug != nullptr && (mDebug->mFlags & ModelSceneDebug::Flag_DebugClearColor) != 0;

    GPUStressAnalyzer* analyzer = nullptr;
    if (mGPUStressAnalyzer != nullptr && (mGPUStressAnalyzer->getStatusFlags() & 1) != 0 &&
        mConfig->isGpuStressAnalyzerEnabled()) {
        if (!mGI.isCubeMapReady()) {
            if (mDebug == nullptr || mDebug->getVisualizeMask() == 0)
                analyzer = mGPUStressAnalyzer;
        }
    }

    mBuffer.calcView(draw_context, &context, render_buffer, expand_hiz, debug_clear_color,
                     param & 1, analyzer);
}

// NON_MATCHING: only the instruction selection, scheduling and register allocation differ. The
// original scales the view index of the callback argument in two steps while this build folds them
// into one and assigns the temporaries to other registers. The operations and the control flow are
// identical.
void ModelScene::drawBackground(agl::DrawContext* draw_context, s32 view) const {
    const ModelSceneContext& context = mViews[view];
    if (!context.isDrawEnabled())
        return;

    if (mPassCallback != nullptr)
        mPassCallback->drawModelSceneBG(
            draw_context, 0, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

    mGI.drawLightMap(draw_context, context);

    if (!mBuffer.isPreDeferredShadingValid(context))
        mShadow.drawStaticDepthShadow(draw_context, const_cast<ModelSceneContext*>(&context));

    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal))
        mFx.drawDecalBG(draw_context, const_cast<ModelSceneContext*>(&context));

    if ((context.mFlags & 4) != 0) {
        mGI.drawEnvCubeMap(draw_context, context);

        if (mSnapshotTextureMgr != nullptr &&
            mConfig->isFeatureEnabled(ModelSceneConfig::Feature::SnapShot)) {
            ModelSceneContext& mutable_context = const_cast<ModelSceneContext&>(context);
            // 0x15 has no enumerator in PassTextureType yet.
            const auto pass = static_cast<ModelRenderContext::PassTextureType>(0x15);
            mutable_context.pushPassTexture(pass, mEnv.mSnapshotTextureSampler);
            mSnapshotTextureMgr->drawTexture(draw_context, &mutable_context);
            mutable_context.popPassTexture(pass);
        }
    }

    if (mPassCallback != nullptr)
        mPassCallback->drawModelSceneBG(
            draw_context, 1, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));
}

// NON_MATCHING: only the instruction order of the tail differs. The compiler interleaves the
// construction of the core mask and the register restores of the epilogue differently and assigns
// the three mask bits to other registers; the set of instructions and the function size are the
// same.
void ModelScene::calc(sead::WorkerMgr* worker, u32 type, u32 num, u32 first_job) {
    // A first job index of zero means the queue is empty, so the jobs of the previous frame are
    // dropped.
    if (first_job == 0)
        mFrameJQ.clear();

    if (type > 1) {
        // Jobs that run once per scene: the job argument is the step index.
        for (u32 i = 0; i < num; ++i) {
            mFrameJQ.enque(&mJobs[first_job + i]);
            Job& job = mJobs[first_job + i];
            job.mType = static_cast<s32>(type);
            job.mArg1 = static_cast<s32>(i);
            job.mArg2 = 0;
        }
        first_job += num;
    } else {
        // Jobs that run once per view: the job arguments are the step index and the view index.
        for (u32 i = 0; i < num; ++i) {
            s32 view_index = 0;
            for (const ModelSceneContext& view : mViews) {
                if (view.isDrawEnabled()) {
                    mFrameJQ.enque(&mJobs[first_job]);
                    Job& job = mJobs[first_job];
                    job.mType = static_cast<s32>(type);
                    job.mArg1 = static_cast<s32>(i);
                    job.mArg2 = view_index;
                    ++first_job;
                }
                ++view_index;
            }
        }
    }

    if (worker != nullptr) {
        const sead::CoreIdMask cores{sead::CoreId::cMain, sead::CoreId::cSub1, sead::CoreId::cSub2};
        worker->pushJobQueue("ModelScene::calc", &mFrameJQ, cores, sead::SyncType::cNoSync,
                             sead::JobQueuePushType::cForward);
        return;
    }

    // Without a worker manager the jobs run one after another.
    for (u32 i = 0; i < first_job; ++i)
        mJobs[i].invoke();
}

// NON_MATCHING: only register allocation, instruction selection and scheduling differ. The
// original keeps the view context and the draw context in different registers, uses the 32-bit
// multiply-add form for the view lookups where this build uses the 64-bit one, and initialises the
// alpha-mask argument slot elsewhere. The operations and the control flow are identical (2684 vs
// 2664 bytes).
void ModelScene::drawOpa(agl::DrawContext* draw_context, s32 view) const {
    ModelSceneContext& context = const_cast<ModelSceneContext&>(mViews[view]);
    if (!context.isDrawEnabled())
        return;

    mBuffer.allocRenderBuffer(draw_context, &context, mDebug);

    RenderBufferContext* buffer_context = mBuffer.mRenderBufferContext;
    context.bindDefaultFrameBuffer(draw_context, false);

    if (!mBuffer.isPreDeferredShadingValid(context))
        mShadow.drawDepthShadow(draw_context, &context);

    mGI.drawPlanarReflection(draw_context, &context);

    if (mPassCallback != nullptr)
        mPassCallback->drawModelSceneOpa(
            draw_context, 0, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

    const bool bind_gbuffer = mBuffer.bindGBuffer(draw_context, &context);
    const bool draw_z_pre_pass = mBuffer.drawZPrePass(draw_context, &context);

    // bVar2: the G-Buffer or the Z pre-pass was drawn, so the deferred shading passes follow.
    bool gbuffer_used = false;
    // bVar3: the pre-deferred-shading pass was set up and has to be invalidated afterwards.
    bool pre_shading_used = false;

    if (bind_gbuffer) {
        mBuffer.drawGBufferOpa(draw_context, context);

        if (mPassCallback != nullptr)
            mPassCallback->drawModelSceneOpa(
                draw_context, 2, const_cast<ModelScene*>(this),
                const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

        if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::XluSeal))
            mBuffer.drawGBufferXluSeal(draw_context, context);

        mBuffer.drawGBufferOpaBlend(draw_context, &context);

        if (mPassCallback != nullptr)
            mPassCallback->drawModelSceneOpa(
                draw_context, 3, const_cast<ModelScene*>(this),
                const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

        if (!mBuffer.isPreDeferredShadingValid(context)) {
            if (mPassCallback != nullptr)
                mPassCallback->drawModelSceneOpa(
                    draw_context, 1, const_cast<ModelScene*>(this),
                    const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

            if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Xlu))
                mBuffer.drawGBufferXlu(draw_context, &context, false);

            if (mPassCallback != nullptr)
                mPassCallback->drawModelSceneOpa(
                    draw_context, 7, const_cast<ModelScene*>(this),
                    const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

            mBuffer.expandGBuffer(draw_context, &context);
        } else {
            if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Xlu))
                mBuffer.drawGBufferXluOpa(draw_context, context);

            mBuffer.beginGBufferPreShading(draw_context, &context, mGI);

            if (mPassCallback != nullptr)
                mPassCallback->drawModelSceneOpa(
                    draw_context, 4, const_cast<ModelScene*>(this),
                    const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

            mShadow.drawDepthShadow(draw_context, &context);
            mShadow.drawSSAO(draw_context, &context, *buffer_context);
            mBuffer.drawGBufferPreShading(draw_context, &context, mShadow);
            mShadow.releaseSSAO(&context);

            if (mPassCallback != nullptr)
                mPassCallback->drawModelSceneOpa(
                    draw_context, 6, const_cast<ModelScene*>(this),
                    const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

            mBuffer.endGBufferPreShading(draw_context, &context);

            if (ParticleMgr::instance()->isBatchProcessStreamOutEnabled() &&
                (context.mParticleFlags & 2) != 0)
                ParticleMgr::instance()->BatchCalculationStreamOutEmitter(
                    draw_context, context.mParticleDrawArg, 2);

            pre_shading_used = true;
        }

        gbuffer_used = true;
    } else if (draw_z_pre_pass) {
        if (mPassCallback != nullptr)
            mPassCallback->drawModelSceneOpa(
                draw_context, 7, const_cast<ModelScene*>(this),
                const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

        mBuffer.expandGBuffer(draw_context, &context);
        gbuffer_used = true;
    }

    // The pass callback is invoked unconditionally after the G-Buffer/Z pre-pass branch chain,
    // even when neither pass ran.
    if (mPassCallback != nullptr)
        mPassCallback->drawModelSceneOpa(
            draw_context, 8, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

    if (gbuffer_used) {
        if (!pre_shading_used)
            mFx.drawVolumeMask(draw_context, &context, *buffer_context, &mShadow);

        if (mShadow.isDepthShadowEnabled() &&
            (mShadow.mDepthShadowCascadeMask & (1 << context.mViewIndex)) != 0) {
            mShadow.mDepthShadowInfo.getDepthShadow(context.mViewIndex).mShadowMap.freeHalf();
        }

        mGI.drawLocalReflection(draw_context, &context, *buffer_context);

        if (mPassCallback != nullptr)
            mPassCallback->drawModelSceneOpa(
                draw_context, 9, const_cast<ModelScene*>(this),
                const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

        mGI.drawLightPrePass(draw_context, &context, *buffer_context);
        buffer_context->release(context.mViewIndex, 0x20000);

        if (mPassCallback != nullptr)
            mPassCallback->drawModelSceneOpa(
                draw_context, 0xa, const_cast<ModelScene*>(this),
                const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

        if (mGI.isLightPrePassEnabled()) {
            mGI.drawSSII(draw_context, &context, *buffer_context,
                         mGI.mLightPrePass->getContext(context.mViewIndex)
                             .mLightBufferSampler.getTextureData());
        }

        // 0x200 has no enumerator in ModelSceneContext's render flags yet.
        if ((context.mRenderFlags & 0x200) == 0)
            buffer_context->release(context.mViewIndex, 4);

        if (!pre_shading_used)
            mShadow.drawSSAO(draw_context, &context, *buffer_context);

        mShadow.drawShadowPrePass(draw_context, &context, *buffer_context);

        if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Decal)) {
            mFx.drawDecal(draw_context, &context, *buffer_context, &mShadow);
            mFx.drawDecalTrailShadowPrePassAlpha(
                draw_context, context.mViewIndex, *buffer_context, mShadow.mShadowPrePass,
                &mShadow.mShadowPrePass->getView(context.mViewIndex).mSampler.getTextureData());
        }

        mGI.drawSSSSS(draw_context, &context);

        if (mPassCallback != nullptr)
            mPassCallback->drawModelSceneOpa(
                draw_context, 0xb, const_cast<ModelScene*>(this),
                const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

        if (mBuffer.isDeferredShadingValid(context)) {
            mBuffer.beginDeferredShading(draw_context, &context);

            if (mPassCallback != nullptr)
                mPassCallback->drawModelSceneOpa(
                    draw_context, 0xc, const_cast<ModelScene*>(this),
                    const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

            mBuffer.drawDeferredShading(draw_context, &context);

            if (mPassCallback != nullptr)
                mPassCallback->drawModelSceneOpa(
                    draw_context, 0xd, const_cast<ModelScene*>(this),
                    const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

            mBuffer.endDeferredShading(draw_context, &context);
        }
    }

    context.bindDefaultFrameBuffer(draw_context, false);

    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OpaqueAlphaMask)) {
        // The option forces the alpha-masked models into the pass with an extra mask bit.
        const u32 mask = (mOptionFlags & 0x10000) != 0 ? 0x20000200 : 0x20000000;
        ModelRenderContext::DrawArg arg(
            "Model(Opa+AlphaMask)", context.getRenderQueue(ModelSceneContext::QueueType::Opa),
            sead::BitFlag<u32>(mask), 0, static_cast<ModelEnum::ShaderAssignType>(0), 0, 0x20,
            0xffff);
        arg.mPassIndex = 1;
        context.draw(draw_context, arg);
    }

    if (pre_shading_used)
        mBuffer.invalidateGBufferPreShading(&context, mGI);

    mBuffer.drawOutline(draw_context, &context);

    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::DepthSilhouette)) {
        context.drawQueue(draw_context, "Model(DepthSilhoutte/ZOnly)",
                          ModelSceneContext::QueueType::Opa, sead::BitFlag<u32>(1), 0,
                          static_cast<ModelEnum::ShaderAssignType>(3),
                          ModelSceneContext::ViewProjType::View, 2, 0xffff);
    }

    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::OpaqueAlphaMask)) {
        context.drawQueue(draw_context, "Model(AfterDepthSilhoutte/Opa+AlphaMask)",
                          ModelSceneContext::QueueType::Opa, sead::BitFlag<u32>(3), 0,
                          static_cast<ModelEnum::ShaderAssignType>(0),
                          ModelSceneContext::ViewProjType::View, 0x20, 0xffff);
    }

    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Xlu)) {
        context.drawQueue(draw_context, "Model(XluDepthFill)", ModelSceneContext::QueueType::Xlu,
                          sead::BitFlag<u32>(0x10), 0, static_cast<ModelEnum::ShaderAssignType>(0),
                          ModelSceneContext::ViewProjType::View, 0x20, 0xffff);
    }

    if (!gbuffer_used)
        mBuffer.expandDepthBuffer(draw_context, &context);

    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::XluSeal)) {
        context.drawQueue(draw_context, "Model(XluSeal)", ModelSceneContext::QueueType::Xlu,
                          sead::BitFlag<u32>(0x100), 0, static_cast<ModelEnum::ShaderAssignType>(0),
                          ModelSceneContext::ViewProjType::View, 0x30, 0xffff);
    }

    if (mDebug != nullptr)
        mDebug->drawVisualizeOpa(draw_context, &context);

    mBuffer.releaseOpa(context);
    mShadow.releaseShadowPrePass(&context);
    mShadow.releaseSSAO(&context);

    if (mPassCallback != nullptr)
        mPassCallback->drawModelSceneOpa(
            draw_context, 0xe, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

    mGI.copyForSSIIReprojection(draw_context, &context, *buffer_context);
    context.bindDefaultFrameBuffer(draw_context, false);
}

// NON_MATCHING: only register allocation and instruction scheduling differ. The original reloads
// the view index at a different point and assigns the context and the draw context to other
// registers. The operations and the control flow are identical (1248 vs 1244 bytes).
void ModelScene::drawXlu(agl::DrawContext* draw_context, s32 view) const {
    ModelSceneContext& context = const_cast<ModelSceneContext&>(mViews[view]);
    if (!context.isDrawEnabled())
        return;

    RenderBufferContext* buffer_context = mBuffer.mRenderBufferContext;
    context.bindDefaultFrameBuffer(draw_context, false);

    if ((buffer_context->getContext(context.mViewIndex).mRenderFlags &
         RenderBufferContext::Context::RenderFlag_Water) != 0) {
        mBuffer.updateIndirectBuffer(draw_context, &context, "UpdateIndirect(Water)");
    }

    if (mPassCallback != nullptr)
        mPassCallback->drawModelSceneXlu(
            draw_context, 0, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

    if ((buffer_context->getContext(context.mViewIndex).mRenderFlags &
         RenderBufferContext::Context::RenderFlag_Water) != 0) {
        if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::NormalDrawer))
            mFx.drawWaterNormalModify(draw_context, &context, *buffer_context);

        if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::XluWater)) {
            context.drawQueue(draw_context, "Model(OpaWater)", ModelSceneContext::QueueType::Opa,
                              sead::BitFlag<u32>(0x100), 0,
                              static_cast<ModelEnum::ShaderAssignType>(0),
                              ModelSceneContext::ViewProjType::View, 0x20, 0xffff);
            context.drawQueue(draw_context, "Model(XluWater)", ModelSceneContext::QueueType::Xlu,
                              sead::BitFlag<u32>(0x400), 0,
                              static_cast<ModelEnum::ShaderAssignType>(0),
                              ModelSceneContext::ViewProjType::View, 0x20, 0xffff);
        }

        context.drawParticle(draw_context, *buffer_context, ParticlePass::Water,
                             ParticleShaderType::Normal, 0, nullptr);

        if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::NormalDrawer))
            mFx.releaseWaterNormalModify(context.mViewIndex);
    }

    if (mPassCallback != nullptr)
        mPassCallback->drawModelSceneXlu(
            draw_context, 1, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::Xlu)) {
        context.drawQueue(draw_context, "Model(Xlu)", ModelSceneContext::QueueType::Xlu,
                          sead::BitFlag<u32>(0x20000000), 0,
                          static_cast<ModelEnum::ShaderAssignType>(0),
                          ModelSceneContext::ViewProjType::View, 0x20, 0xffff);
    }

    if (mFx.isCloudEnabled() && !mFx.isCloudDrawReduceBufffer() && !mFx.isCloudDrawAllocBufffer())
        mFx.drawCloud(draw_context, &context);

    if ((buffer_context->getContext(context.mViewIndex).mRenderFlags &
         RenderBufferContext::Context::RenderFlag_Indirect) != 0) {
        mBuffer.updateIndirectBuffer(draw_context, &context, "UpdateIndirect(Xlu)");
    }

    // Slot 0x11 of the pass textures has no enumerator in PassTextureType yet.
    mGI.copyForLocalReflection(
        draw_context, &context,
        context
            .mPassTextures[static_cast<s32>(static_cast<ModelRenderContext::PassTextureType>(0x11))]
            ->getTextureData());

    if (mConfig->isFeatureEnabled(ModelSceneConfig::Feature::XluIndirect)) {
        context.drawQueue(draw_context, "Model(OpaIndirect)", ModelSceneContext::QueueType::Opa,
                          sead::BitFlag<u32>(0x8), 0, static_cast<ModelEnum::ShaderAssignType>(0),
                          ModelSceneContext::ViewProjType::View, 0x20, 0xffff);
        context.drawQueue(draw_context, "Model(XluIndirect)", ModelSceneContext::QueueType::Xlu,
                          sead::BitFlag<u32>(0x3), 0, static_cast<ModelEnum::ShaderAssignType>(0),
                          ModelSceneContext::ViewProjType::View, 0x20, 0xffff);
    }

    if ((buffer_context->getContext(context.mViewIndex).mRenderFlags &
         RenderBufferContext::Context::RenderFlag_ReducedBuffer) != 0 &&
        mBuffer.beginReducedBuffer(draw_context, &context,
                                   (buffer_context->getContext(context.mViewIndex).mRenderFlags &
                                    RenderBufferContext::Context::RenderFlag_ReducedQuarter) !=
                                       0)) {
        context.drawQueue(draw_context, "Model(ReducedBuffer/Xlu)",
                          ModelSceneContext::QueueType::Xlu, sead::BitFlag<u32>(0xc), 0,
                          static_cast<ModelEnum::ShaderAssignType>(0),
                          ModelSceneContext::ViewProjType::View, 0x20, 0xffff);
        mBuffer.endReducedBuffer(draw_context, &context);
    }

    mShadow.drawShadowMask(draw_context, &context, *buffer_context);
    context.bindDefaultFrameBuffer(draw_context, false);
}

// NON_MATCHING: only register allocation and instruction scheduling differ. This build assigns the
// view context, the draw context and the buffer context to different registers and uses the 64-bit
// multiply-add form for the view lookups where the original uses the 32-bit one. The operations
// and the control flow are identical (716 vs 716 bytes).
void ModelScene::drawPostEffects(agl::DrawContext* draw_context, s32 view) const {
    ModelSceneContext& context = const_cast<ModelSceneContext&>(mViews[view]);
    if (!context.isDrawEnabled())
        return;

    RenderBufferContext* buffer_context = mBuffer.mRenderBufferContext;
    context.bindDefaultFrameBuffer(draw_context, false);

    const bool bound_layer = isBoundLayer();

    if (mPassCallback != nullptr)
        mPassCallback->drawModelScenePfx(
            draw_context, 0, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

    if (bound_layer) {
        const RenderBufferContext::Context& screen_buffer =
            buffer_context->getContext(context.mViewIndex);

        const agl::TextureData* dof_texture = nullptr;
        if ((screen_buffer.mValidFlags & RenderBufferContext::Context::ValidFlag_FullColor) != 0)
            dof_texture = &screen_buffer.mBufferData[0].mSampler2.getTextureData();

        mPfx.drawDOF(draw_context, &context, dof_texture);
        mPfx.drawGlareFilter(draw_context, context);
        mFx.drawRadialBlur(draw_context, &context,
                           buffer_context->getContext(context.mViewIndex)
                               .mBufferData[1]
                               .mSampler0.getTextureData());
        mFx.drawRadialBlur2D(draw_context, &context,
                             buffer_context->getContext(context.mViewIndex)
                                 .mBufferData[0]
                                 .mSampler0.getTextureData(),
                             buffer_context->getContext(context.mViewIndex)
                                 .mBufferData[1]
                                 .mSampler0.getTextureData());
    }

    // The passes 7 and 9 have no enumerators in ParticlePass yet.
    context.drawParticle(draw_context, *buffer_context, static_cast<ParticlePass>(7),
                         ParticleShaderType::Normal, 0, nullptr);

    const agl::TextureData* bloom_depth = mBuffer.selectBloomDepth(context.mViewIndex);
    drawModelXluZPrePass(draw_context, &context, &bloom_depth);

    context.drawParticle(draw_context, *buffer_context, static_cast<ParticlePass>(9),
                         ParticleShaderType::Normal, 0, nullptr);

    if (mDebug != nullptr)
        mDebug->drawVisualizeXlu(draw_context, &context);

    releaseTexture_(draw_context, context.mViewIndex);
    mBuffer.releaseXlu(context);
    mPfx.drawAutoExposure(draw_context, &context);

    if (bound_layer) {
        mPfx.drawFlareFilter(draw_context, context, *context.mFrameBuffer->getRenderTargetColor(0));
        mPfx.drawBloom(draw_context, &context, bloom_depth);
        mFx.drawOccludedEffect(draw_context, context);
    }

    if (mPassCallback != nullptr)
        mPassCallback->drawModelScenePfx(
            draw_context, 2, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

    buffer_context->release(view, 0xffffe7fe);
}

void ModelScene::addParticleGroup(s32 group, s32 view) {
    if (view >= 0) {
        ModelSceneContext& context = mViews[view];
        context.mParticleDrawArg->addParticleGroup(group);
        // Adding group 0 tells the context that it draws the scene's default particle group.
        if (group == 0)
            context.mParticleFlags |= 0x10;
        return;
    }

    for (ModelSceneContext& context : mViews) {
        context.mParticleDrawArg->addParticleGroup(group);
        if (group == 0)
            context.mParticleFlags |= 0x10;
    }
}

void ModelScene::clearParticleGroup(s32 view) {
    if (view >= 0) {
        ModelSceneContext& context = mViews[view];
        context.mParticleDrawArg->clearParticleGroup();
        context.mParticleFlags &= ~0x10u;
        return;
    }

    for (ModelSceneContext& context : mViews) {
        context.mParticleDrawArg->clearParticleGroup();
        context.mParticleFlags &= ~0x10u;
    }
}

// NON_MATCHING: the light map manager pointer is reloaded for the second and the third lookup where
// the original keeps the first lookup's value in a register, and the block that selects the default
// sampler of the loop is laid out differently. The operations and the control flow are identical
// (948 vs 944 bytes).
void ModelScene::setParticleDrawArg_(s32 view) {
    ParticleMgr* const mgr = ParticleMgr::instance();
    if (mgr == nullptr)
        return;

    ModelSceneContext& context = mViews[view];
    ParticleDrawArg* const arg = context.mParticleDrawArg;
    arg->mScene = this;

    if (mGI.mLightMapMgr != nullptr) {
        // The sampler every particle falls back to while the light map it asks for is missing.
        const agl::TextureSampler* const default_sampler = sDefaultPassTextureSamplers[10];

        const agl::lght::LightMap* light_map = nullptr;

        // Entries 1 and 2 are the light maps the Z and Y fog of the particles are taken from.
        s32 index = mGI.mLightMapMgr->searchIndex(mgr->mShaderTextureName0);
        if (index != -1)
            light_map = &mGI.mLightMapMgr->mLightMaps[index];
        if (light_map != nullptr)
            arg->mLightMapSamplers[1] = &light_map->mTextureSampler;

        light_map = nullptr;
        index = mGI.mLightMapMgr->searchIndex(mgr->mShaderTextureName1);
        if (index != -1)
            light_map = &mGI.mLightMapMgr->mLightMaps[index];
        if (light_map != nullptr)
            arg->mLightMapSamplers[2] = &light_map->mTextureSampler;

        // Entries 3 to 10 are the light maps the particle configuration declares.
        for (s32 i = 0; i < 8; ++i) {
            light_map = nullptr;
            index = mGI.mLightMapMgr->searchIndex(
                ApplicationPackage::instance()->getParticleConfig()->getLightMapName(i));
            if (index != -1)
                light_map = &mGI.mLightMapMgr->mLightMaps[index];
            arg->mLightMapSamplers[3 + i] =
                light_map != nullptr ? &light_map->mTextureSampler : default_sampler;
        }
    }

    arg->mLightMapSamplers[11] = mEnv.mEnvMapSampler;

    if (const agl::env::EnvObjSet* set = mEnvObjSetMgr.searchEnvObjSet(mgr->mShaderTextureName2)) {
        arg->setZFog(
            sead::DynamicCast<agl::env::Fog>(set->getObject(agl::env::Fog::sTypeInfo->id, 0)));
        arg->setYFog(
            sead::DynamicCast<agl::env::Fog>(set->getObject(agl::env::Fog::sTypeInfo->id, 1)));
    }

    arg->mShadow = &mShadow;
    arg->mFx = &mFx;

    if (mGI.mLightPrePass != nullptr)
        arg->mLightMapSamplers[12] =
            &mGI.mLightPrePass->getContext(context.mViewIndex).mLightBufferSampler;

    arg->mRenderContext = &context;
    arg->mLayer = context.mLayer;

    if (mPfx.mHDRCompose != nullptr) {
        const f32 exposure = mPfx.mHDRCompose->mContexts[context.mViewIndex].mExposure;
        arg->mDepthScale = 1.0f / sead::Mathf::pow(2.0f, exposure);
    }
}

// NON_MATCHING: the view loop is rotated differently (its entry test compares the view count
// against one instead of zero), the view bit is shifted with an explicit widened index and the
// group view mask is updated through base-plus-index addressing instead of a biased base; the
// operations and the control flow are identical.
void ModelScene::calcParticleGroupInfo() {
    ParticleMgr* const mgr = ParticleMgr::instance();
    mParticleScene->mScene = this;
    sead::MemUtil::fillZero(mParticleScene->mGroupViewMask, sizeof(mParticleScene->mGroupViewMask));

    const ModelSceneContext* const views = mViews.getBufferPtr();
    const s32 num_views = mViews.size();
    for (s32 view_index = 0; view_index < num_views; ++view_index) {
        const ModelSceneContext& context = views[view_index];
        const ParticleDrawArg* arg = context.mParticleDrawArg;
        if (arg->mParticleGroupCount < 0)
            continue;

        // Group 63 is the group that every context with particle groups draws; the groups that
        // were added to the context follow it.
        for (s32 i = 0; i <= arg->mParticleGroupCount; ++i) {
            const s32 group = i == 0 ? 0x3f : arg->mParticleGroupList[i - 1];
            mgr->addGroupInfo(group, mParticleScene);
            mParticleScene->mGroupViewMask[group] |= 1u << view_index;
        }
    }
}

bool ModelScene::isForceZPrePassEnabled(s32 view) const {
    return mBuffer.isZPrePassEnabled(mViews[view]) && mConfig->isZPrePassSelectable();
}

// NON_MATCHING: the PFX callback's view address is computed with a wider multiply of the same
// zero-extended view index and stride. The callback is loaded before selecting the view.
void ModelScene::drawModelXluZPrePass(agl::DrawContext* draw_context, ModelSceneContext* context,
                                      const agl::TextureData** bloom_depth) const {
    const auto& pass = mJobQueue.mViewData[context->mRenderViewIndex].mXluZPrePass;
    const sead::BitFlag<u32> mask(bloom_depth == nullptr ? 0x200000 : 0x20000000);
    if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::XluZPrePass) || !pass.isValid(mask))
        return;

    if (bloom_depth) {
        if (mPassCallback) {
            auto& view = mViews[context->mViewIndex];
            mPassCallback->drawModelScenePfx(draw_context, 1, const_cast<ModelScene*>(this),
                                             const_cast<ModelSceneContext*>(&view));
        }
        if (mConfig->isBloomCorrectDepth()) {
            if ((mFeatureFlags & 1) && mPfx.isBloomEnabled(context->mViewIndex)) {
                const auto* bloom = mPfx.mBloom;
                if (bloom->isDepthEnabled(1) || bloom->isDepthEnabled(0) ||
                    bloom->isDepthEnabled(2)) {
                    auto& screen = mBuffer.mRenderBufferContext->getContext(context->mViewIndex);
                    screen.mBufferData[0].enableHiZ(false);
                }
            }
            *bloom_depth = nullptr;
        }
        if (pass.needsIndirectBuffer())
            mBuffer.updateIndirectBuffer(draw_context, context, "UpdateIndirect(XluZPrePass)");
    }

    context->bindDefaultFrameBuffer(draw_context, false);
    pass.draw(draw_context, *context, mask, true);
}

void ModelScene::releaseTexture_(agl::DrawContext* draw_context, s32 view) const {
    ModelSceneContext& context = const_cast<ModelSceneContext&>(mViews[view]);
    if ((context.mFlags & 8) == 0)
        return;

    mShadow.releaseDepthShadow(draw_context, context, true);
    mGI.releaseLightPrePass(context);
    mGI.releaseSSSSS(context);
    mGI.releasePlanarReflection(context);
    mGI.releaseLocalReflection(context);
    mFx.releaseVolumeMaskTexture(context.mViewIndex);
    context.mFlags &= ~8u;
}

// NON_MATCHING: one more callee-saved register holds the address of the context's view index, so
// the prologue, the epilogue and the schedule of the independent loads and calls differ; the
// operations and the control flow are identical.
void ModelScene::drawFinalImage(agl::DrawContext* draw_context, s32 view) const {
    ModelSceneContext& context = const_cast<ModelSceneContext&>(mViews[view]);
    if ((context.mFlags & 1) == 0)
        return;

    if (mPassCallback != nullptr)
        mPassCallback->drawModelSceneFinalImage(
            draw_context, 0, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

    releaseTexture_(draw_context, context.mViewIndex);

    mBuffer.drawFinalImage(draw_context, &context, mPfx, (mRenderFlags & 8) != 0);

    mBuffer.mRenderBufferContext->release(view, 0xffffffff);

    // The particle draw argument keeps the view matrix and the camera position of the frame that
    // was just drawn.
    ParticleDrawArg* arg = context.mParticleDrawArg;
    arg->mCameraDirection = arg->mCameraPosition;
    arg->mInvViewMatrix = arg->mViewMatrix;

    if (mPassCallback != nullptr)
        mPassCallback->drawModelSceneFinalImage(
            draw_context, 1, const_cast<ModelScene*>(this),
            const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));
}

// NON_MATCHING: only the register allocation and the order of the independent setup instructions
// differ; the operations and the control flow are identical.
void ModelScene::drawProcedural(s32 index, ModelRenderCache* cache) const {
    agl::DrawContext* draw_context = cache->mDrawContext;
    const s32 view_index = cache->mViewIndex;
    ModelSceneContext& context = const_cast<ModelSceneContext&>(mViews[view_index]);

    switch (index) {
    case 0:
        // The occlusion queries of the scene are drawn once for every view and frame; the flag
        // then makes the render caches load them.
        if ((context.ModelRenderContext::mFlags & ModelRenderContext::Flag_LoadOcclusionQuery) != 0)
            break;
        mOcclusionQueryDrawer->draw(draw_context, context.mViewIndex);
        cache->mRenderFlags |= ModelRenderCache::Flag_LoadOcclusionQuery;
        context.ModelRenderContext::mFlags |= ModelRenderContext::Flag_LoadOcclusionQuery;
        break;
    case 1: {
        mFx.drawDecalTrail(draw_context, view_index, *mBuffer.mRenderBufferContext);

        const sead::BitFlag<u32> mask(0x200000);
        const ModelViewData& view_data = mJobQueue.mViewData[context.mRenderViewIndex];
        if (!mConfig->isFeatureEnabled(ModelSceneConfig::Feature::XluZPrePass) ||
            !view_data.mXluZPrePass.isValid(mask))
            break;
        context.bindDefaultFrameBuffer(draw_context, false);
        view_data.mXluZPrePass.draw(draw_context, context, mask, true);
        break;
    }
    case 2: {
        RenderBufferContext* buffer_context = mBuffer.mRenderBufferContext;
        const RenderBufferContext::Context& screen_buffer =
            buffer_context->getContext(context.mViewIndex);
        GBuffer* gbuffer = screen_buffer.mGBuffer;

        mShadow.releaseDepthShadow(draw_context, context, false);
        // Slot 0x10 of the pass textures has no enumerator in PassTextureType yet.
        cache->mPassTextures[16] =
            &gbuffer->mPreShadingTextures[static_cast<s32>(GBuffer::PreShadingBufferType::Expand)]
                 .mSampler;

        // The half resolution shadow map of the view fills the first two pass texture slots.
        const agl::sdw::DepthShadow& depth_shadow =
            mShadow.mDepthShadowInfo.getDepthShadow(context.mViewIndex);
        if (depth_shadow.mShadowMap.mCreateHalf.ref()) {
            const agl::TextureSampler* sampler = &depth_shadow.mShadowMap.mHalfSampler;
            context.mPassTextures[0] = sampler;
            context.mPassTextures[1] = sampler;
            cache->mPassTextures[0] = sampler;
            cache->mPassTextures[1] = sampler;
        }

        mFx.drawVolumeMask(draw_context, &context, *buffer_context, &mShadow);

        if (mPassCallback != nullptr)
            mPassCallback->drawModelSceneOpa(
                draw_context, 5, const_cast<ModelScene*>(this),
                const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

        const agl::lght::LightPrePass* light_pre_pass =
            mGI.isLightPrePassEnabled() ? mGI.mLightPrePass : nullptr;
        gbuffer->forwardPreShadingStepAfterShadow(draw_context, context.mViewIndex, light_pre_pass);
        gbuffer->bindRenderBuffer(draw_context, GBuffer::Resolution::Half);
        cache->setChannelMask(gbuffer->mPreShadingColorMask);
        cache->mGraphicsContext.applyColorMask(draw_context);
        break;
    }
    case 3: {
        const RenderBufferContext::Context& screen_buffer =
            mBuffer.mRenderBufferContext->getContext(context.mViewIndex);
        GBuffer* gbuffer = screen_buffer.mGBuffer;

        // These pass texture slots have no enumerators in PassTextureType yet.
        context.pushPassTexture(
            static_cast<ModelRenderContext::PassTextureType>(0x10),
            &gbuffer->mPreShadingTextures[static_cast<s32>(GBuffer::PreShadingBufferType::Expand)]
                 .mSampler);
        context.pushPassTexture(
            static_cast<ModelRenderContext::PassTextureType>(4),
            &gbuffer->mPreShadingTextures[static_cast<s32>(GBuffer::PreShadingBufferType::Shadow)]
                 .mSampler);
        context.pushPassTexture(
            static_cast<ModelRenderContext::PassTextureType>(0x16),
            &gbuffer->mPreShadingTextures[static_cast<s32>(GBuffer::PreShadingBufferType::Fog)]
                 .mSampler);
        context.pushPassTexture(
            static_cast<ModelRenderContext::PassTextureType>(5),
            &gbuffer->mPreShadingTextures[static_cast<s32>(GBuffer::PreShadingBufferType::Diffuse)]
                 .mSampler);
        context.pushPassTexture(
            static_cast<ModelRenderContext::PassTextureType>(7),
            &gbuffer->mPreShadingTextures[static_cast<s32>(GBuffer::PreShadingBufferType::Upscale)]
                 .mSampler);

        gbuffer->invalidateGPUWriteCachePreShading(draw_context, "GBufferXlu(Invalidate)");

        if (mPassCallback != nullptr)
            mPassCallback->drawModelSceneOpa(
                draw_context, 1, const_cast<ModelScene*>(this),
                const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

        mBuffer.drawGBufferXlu(draw_context, &context, true);

        if (mPassCallback != nullptr)
            mPassCallback->drawModelSceneOpa(
                draw_context, 7, const_cast<ModelScene*>(this),
                const_cast<ModelSceneContext*>(&mViews[context.mViewIndex]));

        mBuffer.expandGBuffer(draw_context, &context);
        gbuffer->forwardPreShadingStepForXlu(draw_context, context.mViewIndex);
        gbuffer->bindRenderBuffer(draw_context, GBuffer::Resolution::Half);
        break;
    }
    }
}

}  // namespace gsys
