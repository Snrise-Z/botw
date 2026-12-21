#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <mc/seadJobQueue.h>
#include <prim/seadDelegate.h>

#include "KingSystem/Framework/frmActorPhysicsJob.h"
#include "KingSystem/Framework/frmDelegateJob.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
class WorkerMgr;
}  // namespace sead

namespace ksys::frm {

class MCMgr {
    SEAD_SINGLETON_DISPOSER(MCMgr)

public:
    MCMgr();
    virtual void calcFromGsysSystemTask(s32 type, sead::WorkerMgr** worker_mgr);
    virtual ~MCMgr();

    void init(sead::Heap* heap);
    void preCalc();
    void preCalcWorldPre();
    void calcPostBgBaseProcMgr();
    void processAllBaseProcMgrJobsType3();
    void calc();
    void postCalc();
    void requestInvoker3();
    void requestInvoker4OrSound();

    u32 getNumPushedJobQueues() const { return mNumPushedJobQueues; }

private:
    friend class PushPreCalcJob;

    sead::FixedSizeJQ mJobQueue;              // 0x28: shared queue for one-off jobs
    sead::FixedSizeJQ mSecondaryJobQueue;     // 0xc8
    sead::FixedSizeJQ mJobQueues[8];          // 0x168: per-step actor job queues
    sead::FixedSizeJQ mStepTriggerQueues[8];  // 0x668: queues for the extra-job push job

    DelegateJob mControllerJob;                        // 0xb68
    sead::Delegate<MCMgr> mControllerDelegate;         // 0xb80
    DelegateJob mMessageDispatcherJob;                 // 0xba0
    sead::Delegate<MCMgr> mMessageDispatcherDelegate;  // 0xbb8

public:
    u32 mFlags = 0;  // 0xbd8

private:
    // 0xbdc: implicit padding, 8-byte alignment of mJobs
    sead::SafeArray<ActorPhysicsJob, 64> mJobs;  // 0xbe0
    s32 mNumJobs = 0;                            // 0x1be0
    u32 mNumPushedJobQueues = 0;                 // 0x1be4
    u32 mReserved = 0;                           // 0x1be8

    // 0x1bec: implicit padding, 8-byte alignment of the delegate
    sead::Delegate1R<MCMgr, void*, bool> mInvoked2Delegate;  // 0x1bf0
    sead::Delegate1R<MCMgr, void*, bool> mInvoked3Delegate;  // 0x1c10
    sead::Delegate1R<MCMgr, void*, bool> mInvoked4Delegate;  // 0x1c30

    void calcControllerAndUi();
    void calcMessageDispatcher();
    bool invoked2(void* arg);
    bool invoked3_calcEffectMostLikely(void* arg);
    bool invoked4(void* arg);
};
KSYS_CHECK_SIZE_NX150(MCMgr, 0x1c50);

}  // namespace ksys::frm
