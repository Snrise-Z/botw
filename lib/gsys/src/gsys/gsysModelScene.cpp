#include "gsys/gsysModelScene.h"

#include "gsys/gsysGPUStressAnalyzer.h"
#include "gsys/gsysModelMgr.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneDebug.h"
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

}  // namespace gsys
