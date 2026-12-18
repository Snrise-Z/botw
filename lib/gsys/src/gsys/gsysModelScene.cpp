#include "gsys/gsysModelScene.h"

#include <mc/seadCoreInfo.h>
#include <mc/seadWorkerMgr.h>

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
