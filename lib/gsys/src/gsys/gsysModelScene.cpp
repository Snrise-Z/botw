#include "gsys/gsysModelScene.h"

#include <common/aglRenderBuffer.h>
#include <common/aglRenderTarget.h>
#include <mc/seadCoreInfo.h>
#include <mc/seadWorkerMgr.h>

#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Graphics/gsysLayer3D.h"
#include "gsys/gsysGPUStressAnalyzer.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneDebug.h"
#include "gsys/gsysShaderContext.h"
#include "gsys/gsysSnapshotTextureMgr.h"

namespace gsys {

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

}  // namespace gsys
