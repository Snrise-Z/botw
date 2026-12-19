#include "KingSystem/Framework/frmMCMgr.h"

#include <gsys/gsysSystemTask.h>
#include <mc/seadWorkerMgr.h>

#include "KingSystem/ActorSystem/actBaseProcJob.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actDebug.h"
#include "KingSystem/Effect/eftSystem.h"
#include "KingSystem/Framework/frmCalcAwarenessJob.h"
#include "KingSystem/Framework/frmCalcFrameJob1.h"
#include "KingSystem/Framework/frmCalcFrameJob2.h"
#include "KingSystem/Framework/frmCalcPlacementMgrJob.h"
#include "KingSystem/Framework/frmCalcPrioJob.h"
#include "KingSystem/Framework/frmCalcView1Job.h"
#include "KingSystem/Framework/frmCharacterControllerJob.h"
#include "KingSystem/Framework/frmChemicalFarObjJob.h"
#include "KingSystem/Framework/frmClearUnitHandlesJob.h"
#include "KingSystem/Framework/frmLODJob.h"
#include "KingSystem/Framework/frmMarkerJob.h"
#include "KingSystem/Framework/frmParallelGsysCalcModelQueueJob.h"
#include "KingSystem/Framework/frmPushExtraJobsJob.h"
#include "KingSystem/Framework/frmPushPreCalcJob.h"
#include "KingSystem/Framework/frmSetActorJobTypeAndPrioJob.h"
#include "KingSystem/Framework/frmSplitterJob.h"
#include "KingSystem/Framework/frmWorkerSupportThreadMgr.h"
#include "KingSystem/Graphics/gfxSystem.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/System/HavokWorkerMgr.h"
#include "KingSystem/ksys.h"

namespace ksys::frm {

SEAD_SINGLETON_DISPOSER_IMPL(MCMgr)

// NON_MATCHING: the compiler elides the first zero store to mNumJobs because the constructor
// body stores zero to it again, and schedules the default construction of the invoked delegates
// slightly differently. The merged 8-byte clear covering mNumPushedJobQueues and mReserved and
// the final zero store to mNumJobs match the original; object state and behaviour are identical.
MCMgr::MCMgr()
    : mControllerDelegate(this, &MCMgr::calcControllerAndUi),
      mMessageDispatcherDelegate(this, &MCMgr::calcMessageDispatcher) {
    mNumJobs = 0;
}

MCMgr::~MCMgr() = default;

void MCMgr::init(sead::Heap* heap) {
    mJobQueue.initialize(0x25a, heap);
    mJobQueue.setGranularity(1);

    mSecondaryJobQueue.initialize(4, heap);
    mSecondaryJobQueue.setGranularity(1);

    for (int i = 0; i < 5; ++i) {
        mJobQueues[i].initialize(0x25a, heap);
        mJobQueues[i].setGranularity(1);
    }
    for (int i = 5; i < 8; ++i) {
        mJobQueues[i].initialize(0x80, heap);
        mJobQueues[i].setGranularity(1);
    }

    mStepTriggerQueues[0].initialize(0xb, heap);
    mStepTriggerQueues[0].setGranularity(1);
    for (int i = 1; i < 8; ++i) {
        mStepTriggerQueues[i].initialize(1, heap);
        mStepTriggerQueues[i].setGranularity(1);
    }

    gsys::SystemTask::instance()->setMCMgr(this);

    mInvoked2Delegate.bind(this, &MCMgr::invoked2);
    mInvoked3Delegate.bind(this, &MCMgr::invoked3_calcEffectMostLikely);
    mInvoked4Delegate.bind(this, &MCMgr::invoked4);
}

void MCMgr::calcControllerAndUi() {
    ksys::CalcControllerAndUi();
}

void MCMgr::calcMessageDispatcher() {
    ksys::CalcMessageDispatcher();
}

bool MCMgr::invoked2(void*) {
    ksys::CalcWorldMgrPre();
    return true;
}

bool MCMgr::invoked3_calcEffectMostLikely(void*) {
    if (eft::System::instance()) {
        eft::System::instance()->calcMostProbably();
        if (eft::System::instance())
            eft::System::instance()->calcMostProbably2();
    }
    return true;
}

bool MCMgr::invoked4(void*) {
    if (auto* sound_mgr = snd::SoundMgr::instance())
        sound_mgr->updateAudioOutputSettings();
    return true;
}

void MCMgr::calc() {
    WorkerSupportThreadMgr::instance()->waitForTask(3);
}

void MCMgr::postCalc() {
    WorkerSupportThreadMgr::instance()->waitForTask(4);
}

void MCMgr::requestInvoker3() {
    WorkerSupportThreadMgr::instance()->submitRequest(4, &mInvoked3Delegate);
}

void MCMgr::requestInvoker4OrSound() {
    if (WorkerSupportThreadMgr::instance()->isPaused()) {
        if (auto* sound_mgr = snd::SoundMgr::instance())
            sound_mgr->updateAudioOutputSettings();
    } else {
        WorkerSupportThreadMgr::instance()->submitRequest(6, &mInvoked4Delegate);
    }
}

void MCMgr::preCalc() {
    if ((mFlags & 0x14) != 0x14)
        return;

    HavokWorkerMgr::instance()->sync();
    act::BaseProcMgr::instance()->goIdle();
    act::BaseProcMgr::instance()->setEnableExtraJobPush(true);
    mFlags &= ~4u;

    if (!act::BaseProcMgr::instance()->isEnableExtraJobPush())
        return;

    if (mJobQueues[0].getNumJobs() != 0 || mJobQueues[1].getNumJobs() != 0 ||
        mJobQueues[2].getNumJobs() != 0)
        mFlags |= 0x20;
}

void MCMgr::processAllBaseProcMgrJobsType3() {
    act::BaseProcMgr::instance()->setEnableExtraJobPush(true);
    do {
        act::BaseProcMgr::instance()->goIdle();
        act::BaseProcMgr::instance()->processExtraJobsDirectly(act::JobType::Calc3, -1, true);
    } while (act::BaseProcMgr::instance()->isPushActorJobType3());
}

// NON_MATCHING: the compiler places the function-local static jobs at different addresses in
// the local static area and schedules the setup differently. Control flow, calls and object
// state are identical.
void MCMgr::calcPostBgBaseProcMgr() {
    if (!(mFlags & 0x10))
        return;

    const bool enable_extra_job_push = act::BaseProcMgr::instance()->isEnableExtraJobPush();
    if ((mFlags & 0x21) != 0x20 || !enable_extra_job_push)
        return;

    mFlags &= ~0x20u;
    act::BaseProcMgr::instance()->setActorJobTypeAndPrio(act::JobType::Calc1, 0, false);
    act::BaseProcMgr::instance()->setPushingJobs(true);

    if (mJobQueues[0].getNumJobs() != 0)
        HavokWorkerMgr::instance()->pushJobQueue(
            "PostBg::PlayerBefore", &mJobQueues[0],
            sead::CoreIdMask(sead::CoreId::cMain, sead::CoreId::cSub1, sead::CoreId::cSub2),
            sead::SyncType::cCore, sead::JobQueuePushType::cForward);

    if (mJobQueues[1].getNumJobs() != 0) {
        static SetActorJobTypeAndPrioJob sSplitJobPlayerAfter(2);
        mJobQueues[3].clear();
        mJobQueues[3].enque(&sSplitJobPlayerAfter);
        HavokWorkerMgr::instance()->pushJobQueue(
            "SplitJob::PlayerAfter", &mJobQueues[3],
            sead::CoreIdMask(sead::CoreId::cMain, sead::CoreId::cSub1, sead::CoreId::cSub2),
            sead::SyncType::cCore, sead::JobQueuePushType::cForward);
        HavokWorkerMgr::instance()->pushJobQueue(
            "PostBg::PlayerAfter", &mJobQueues[1],
            sead::CoreIdMask(sead::CoreId::cMain, sead::CoreId::cSub1, sead::CoreId::cSub2),
            sead::SyncType::cCore, sead::JobQueuePushType::cForward);
    }

    if (mJobQueues[2].getNumJobs() != 0) {
        static SetActorJobTypeAndPrioJob sSplitJobAllAfter(3);
        mJobQueues[4].clear();
        mJobQueues[4].enque(&sSplitJobAllAfter);
        HavokWorkerMgr::instance()->pushJobQueue(
            "SplitJob::AllAfter", &mJobQueues[4],
            sead::CoreIdMask(sead::CoreId::cMain, sead::CoreId::cSub1, sead::CoreId::cSub2),
            sead::SyncType::cCore, sead::JobQueuePushType::cForward);
        HavokWorkerMgr::instance()->pushJobQueue(
            "PostBg::PlayerAfter", &mJobQueues[2],
            sead::CoreIdMask(sead::CoreId::cMain, sead::CoreId::cSub1, sead::CoreId::cSub2),
            sead::SyncType::cCore, sead::JobQueuePushType::cForward);
    }

    mJobQueues[0].setWaitForMainCore(true);
    mJobQueues[1].setWaitForMainCore(true);
    mJobQueues[2].setWaitForMainCore(true);

    HavokWorkerMgr::instance()->run();
    HavokWorkerMgr::instance()->sync();

    mJobQueues[0].setWaitForMainCore(false);
    mJobQueues[1].setWaitForMainCore(false);
    mJobQueues[2].setWaitForMainCore(false);

    act::BaseProcMgr::instance()->goIdle();
    act::BaseProcMgr::instance()->setEnableExtraJobPush(true);
}

// NON_MATCHING: the compiler places the function-local static jobs at different addresses in
// the local static area and schedules their guard checks differently. Control flow, calls and
// object state are identical.
void MCMgr::preCalcWorldPre() {
    if (!(mFlags & 0x10)) {
        act::BaseProcMgr::instance()->moveExtraJobsToOtherBuffer(act::JobType::Calc3);
        return;
    }
    if (mFlags & 1) {
        act::BaseProcMgr::instance()->moveExtraJobsToOtherBuffer(act::JobType::Calc3);
        return;
    }

    act::BaseProcMgr::instance()->setPushActorJobType3(true);

    static PushExtraJobsJob sPushExtraJobsJob;
    static MarkerJob sMarkerJob;
    static ClearUnitHandlesJob sClearUnitHandlesJobs[8];
    static ChemicalFarObjJob sChemicalFarObjJob;
    static CalcPlacementMgrJob sCalcPlacementMgrJob;

    for (auto& queue : mJobQueues)
        queue.clear();

    for (auto& queue : mStepTriggerQueues) {
        queue.clear();
        queue.enque(&sPushExtraJobsJob);
    }

    HavokWorkerMgr::instance()->pushJobQueue(
        &mStepTriggerQueues[0],
        sead::CoreIdMask(sead::CoreId::cMain, sead::CoreId::cSub1, sead::CoreId::cSub2),
        sead::SyncType::cCore, sead::JobQueuePushType::cForward);
    mNumPushedJobQueues = 0;
    HavokWorkerMgr::instance()->run();
}

// NON_MATCHING: purely codegen differences. The compiler lays out the function-local static
// job objects and their guard variables differently, allocates the various temporaries
// differently, and folds away the redundant inner switch that dispatches on `type` again
// (reachable only from case 2, where the value is known). The behaviour is identical.
void MCMgr::calcFromGsysSystemTask(s32 type, sead::WorkerMgr** worker_mgr) {
    if (!(mFlags & 0x10))
        return;

    auto makeCoreMask = [] {
        sead::CoreIdMask mask;
        mask.OR(sead::CoreId::cMain);
        mask.OR(sead::CoreId::cSub1);
        mask.OR(sead::CoreId::cSub2);
        return mask;
    };

    switch (type) {
    case 0: {
        if (act::ActorDebug::instance() &&
            !act::ActorDebug::instance()->hasFlag(act::ActorDebug::Flag::EnableFrameCalcJobs))
            return;

        if (*worker_mgr == nullptr) {
            CalcAttentionAndVibration();
            CalcPlayReportAndStatsMgr();
            return;
        }

        static CalcFrameJob1 sCalcFrameJob1;
        static CalcFrameJob2 sCalcFrameJob2;

        auto* queue = &mJobQueue;
        queue->clear();
        queue->enque(&sCalcFrameJob1);
        queue->enque(&sCalcFrameJob2);

        if (mFlags & 8) {
            const s32 count = mNumJobs;
            const s32 num = sead::Mathi::min(count, 0x40);
            if ((act::ActorDebug::instance() == nullptr ||
                 act::ActorDebug::instance()->hasFlag(
                     act::ActorDebug::Flag::EnableActorPhysicsJobs)) &&
                count > 0) {
                for (s32 i = 0; i < num; ++i) {
                    if (mJobs[i].mState == 0)
                        queue->enque(&mJobs[i]);
                }
            }
        }
        if (mFlags & 8) {
            const s32 count = mNumJobs;
            const s32 num = sead::Mathi::min(count, 0x40);
            if ((act::ActorDebug::instance() == nullptr ||
                 act::ActorDebug::instance()->hasFlag(
                     act::ActorDebug::Flag::EnableActorPhysicsJobs)) &&
                count > 0) {
                for (s32 i = 0; i < num; ++i) {
                    if (mJobs[i].mState != 0)
                        queue->enque(&mJobs[i]);
                }
            }
        }
        mFlags &= ~8u;

        (*worker_mgr)
            ->pushJobQueue("ksys::CalcParallelGsysInitProcessJob", queue, makeCoreMask(),
                           sead::SyncType::cNoSync, sead::JobQueuePushType::cForward);
        return;
    }
    case 2: {
        if (*worker_mgr == nullptr) {
            if (act::ActorDebug::instance() && !act::ActorDebug::instance()->hasFlag(
                                                   act::ActorDebug::Flag::EnableQuestAndWorldCalc))
                CalcQuestAndEventAndActorDeleteOrPreload();
            CalcParticleAndBaseProcMgr();
        } else {
            static ParallelGsysCalcModelQueueJob sCalcModelQueueJob;

            auto* queue = &mJobQueue;
            queue->clear();
            queue->enque(&sCalcModelQueueJob);
            (*worker_mgr)
                ->pushJobQueue("ParallelGsysCalcModelQueueJob", queue, makeCoreMask(),
                               sead::SyncType::cNoSync, sead::JobQueuePushType::cForward);
        }
        [[fallthrough]];
    }
    case 6:
    case 7:
    case 8:
    case 0xe:
        switch (type) {
        case 6: {
            if (*worker_mgr == nullptr) {
                mMessageDispatcherDelegate.invoke();
            } else {
                auto* queue = &mJobQueue;
                queue->clear();
                queue->enque(&mMessageDispatcherJob);
                (*worker_mgr)
                    ->pushJobQueue("ksys::MessageDispatcher", queue, makeCoreMask(),
                                   sead::SyncType::cNoSync, sead::JobQueuePushType::cForward);
            }
            return;
        }
        case 7: {
            if (mFlags & 1)
                return;
            if (*worker_mgr == nullptr)
                return;

            static CalcView1Job sCalcView1Job;
            static CalcAwarenessJob sCalcAwarenessJob;
            static LODJob sLODJob;

            auto* system = gfx::System::instance();
            auto* queue = &system->getRendererLodQueue();
            queue->enque(&sCalcView1Job);
            queue->enque(&sCalcAwarenessJob);
            queue->enque(&sLODJob);
            WorkerSupportThreadMgr::instance()->waitForTask(6);
            return;
        }
        case 8: {
            if (mFlags & 1)
                return;
            if (*worker_mgr == nullptr) {
                act::BaseProcMgr::instance()->processExtraJobsDirectly(act::JobType::PreCalc, 0,
                                                                       false);
                act::BaseProcMgr::instance()->processExtraJobsDirectly(act::JobType::PreCalc, 2,
                                                                       false);
                return;
            }

            auto* system = gfx::System::instance();
            system->setRendererActive(true);
            (*worker_mgr)
                ->pushJobQueue("renderer-0", &system->getRendererQueue(), makeCoreMask(),
                               sead::SyncType::cNoSync, sead::JobQueuePushType::cForward);
            (*worker_mgr)
                ->pushJobQueue("Awereness+LOD+DL1", &system->getRendererLodQueue(), makeCoreMask(),
                               sead::SyncType::cCore, sead::JobQueuePushType::cForward);

            static PushPreCalcJob sPushPreCalcJob0(act::JobType::PreCalc);
            static PushPreCalcJob sPushPreCalcJob1(act::JobType::Calc2);
            static PushPreCalcJob sPushPreCalcJob2(act::JobType::Calc3);

            act::BaseProcMgr::instance()->setJobType(act::JobType::PreCalc);
            auto* queue = &mJobQueues[2];
            queue->clear();
            queue->enque(&sPushPreCalcJob0);
            queue->enque(&sPushPreCalcJob1);
            queue->enque(&sPushPreCalcJob2);
            (*worker_mgr)
                ->pushJobQueue("PushPreCalcJob", queue, makeCoreMask(), sead::SyncType::cCore,
                               sead::JobQueuePushType::cForward);

            static CalcPrioJob sCalcPrioJobPlayerBefore;
            queue = &mJobQueue;
            queue->clear();
            queue->enque(&sCalcPrioJobPlayerBefore);
            (*worker_mgr)
                ->pushJobQueue("cCalcPrio_PlayerBefore::preCalc", queue, makeCoreMask(),
                               sead::SyncType::cCore, sead::JobQueuePushType::cForward);

            static SplitterJob sSplitterJob(act::JobType::Calc2);
            queue = &mJobQueues[1];
            queue->clear();
            queue->enque(&sSplitterJob);
            (*worker_mgr)
                ->pushJobQueue("splitterJobPlayerAfter", queue, makeCoreMask(),
                               sead::SyncType::cCore, sead::JobQueuePushType::cForward);

            static CalcPrioJob sCalcPrioJobPlayerAfter;
            queue = &mJobQueues[0];
            queue->clear();
            queue->enque(&sCalcPrioJobPlayerAfter);
            (*worker_mgr)
                ->pushJobQueue("cCalcPrio_PlayerAfter::preCalc", queue, makeCoreMask(),
                               sead::SyncType::cNoSync, sead::JobQueuePushType::cForward);

            (*worker_mgr)
                ->pushJobQueue("renderer-2", &system->getRenderer2Queue(), makeCoreMask(),
                               sead::SyncType::cNoSync, sead::JobQueuePushType::cForward);

            if (type != 0xe)
                return;
            [[fallthrough]];
        }
        case 0xe: {
            if (mFlags & 1)
                return;

            if (mJobQueues[4].getNumJobs() != 0) {
                (*worker_mgr)
                    ->pushJobQueue("AllAfter preCalc", &mJobQueues[4], makeCoreMask(),
                                   sead::SyncType::cCore, sead::JobQueuePushType::cForward);
            }

            static CharacterControllerJob sCharacterControllerJob0(act::JobType::PreCalc);
            static CharacterControllerJob sCharacterControllerJob1(act::JobType::Calc1);
            static CharacterControllerJob sCharacterControllerJob2(act::JobType::Calc2);
            static CharacterControllerJob sCharacterControllerJob3(act::JobType::Calc3);

            auto* queue = &mJobQueues[3];
            queue->clear();
            queue->enque(&sCharacterControllerJob0);
            queue->enque(&sCharacterControllerJob1);
            queue->enque(&sCharacterControllerJob2);
            queue->enque(&sCharacterControllerJob3);
            (*worker_mgr)
                ->pushJobQueue("CharacterContorllerJob", queue, makeCoreMask(),
                               sead::SyncType::cCore, sead::JobQueuePushType::cForward);

            mFlags &= ~0x20u;
            act::BaseProcMgr::instance()->setActorJobTypeAndPrio(act::JobType::PreCalc, 3, false);
            act::BaseProcMgr::instance()->setPushingJobs(true);
            (*worker_mgr)->run();
            mFlags |= 4;
            return;
        }
        }
        break;
    }
}

}  // namespace ksys::frm
