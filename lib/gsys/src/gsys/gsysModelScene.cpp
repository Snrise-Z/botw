#include "gsys/gsysModelScene.h"

#include "gsys/gsysGPUStressAnalyzer.h"
#include "gsys/gsysModelSceneConfig.h"
#include "gsys/gsysModelSceneDebug.h"
#include "gsys/gsysSnapshotTextureMgr.h"

namespace gsys {

ModelScene::CreateArg::CreateArg()
    : mNumViews(1), mName(sead::SafeString::cEmptyString), mFlags(0), mAllocateArg() {}

ModelScene::Job::~Job() = default;

// NON_MATCHING: the compiler keeps the job pointer in a callee-saved register for the whole
// function, so every case gets a stack frame instead of only the case that needs one, and it
// evaluates the two comparisons of the background view case in the opposite order. The operations
// and the control flow are identical.
void ModelScene::Job::invoke() {
    switch (mType) {
    case 0:
        mScene->invokeCalcRenderView_(mArg1, mArg2);
        break;
    case 1:
        mScene->invokeCalcDrawBackGroundView_(mArg1, mArg2);
        break;
    case 2: {
        const bool recalc_buffers = (mScene->mRenderFlags & 8) != 0;

        GPUStressAnalyzer* analyzer = nullptr;
        GPUStressAnalyzer* const stress_analyzer = mScene->mGPUStressAnalyzer;
        if (stress_analyzer != nullptr && (stress_analyzer->getStatusFlags() & 1) != 0 &&
            mScene->mConfig->isGpuStressAnalyzerEnabled()) {
            if (!mScene->mGI.isCubeMapReady()) {
                if (mScene->mDebug == nullptr || mScene->mDebug->getVisualizeMask() == 0)
                    analyzer = stress_analyzer;
            }
        }

        mScene->mBuffer.calc(recalc_buffers, analyzer);
        break;
    }
    case 3:
        mScene->invokeCalcWorld_(mArg1);
        break;
    case 4:
        if (mArg1 == 1)
            mScene->mGI.calcGPUDrawBackGround();
        else if (mArg1 == 0)
            mScene->mPfx.calcGPUDrawBackGround();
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

}  // namespace gsys
