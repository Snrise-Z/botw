#pragma once

#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <mc/seadJobQueue.h>
#include <prim/seadDelegate.h>

#include "KingSystem/Framework/frmActorPhysicsJob.h"
#include "KingSystem/Framework/frmDelegateJob.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class WorkerMgr;
}  // namespace sead

namespace ksys::frm {

class MCMgr {
    SEAD_SINGLETON_DISPOSER(MCMgr)

public:
    MCMgr();
    virtual void calcFromGsysSystemTask(s32 type, sead::WorkerMgr** worker_mgr);
    virtual ~MCMgr();

private:
    sead::FixedSizeJQ mJobQueue;                     // 0x28: shared queue for one-off jobs
    sead::FixedSizeJQ _c8;                           // 0xc8
    sead::FixedSizeJQ mCalcPrioPlayerAfterQueue;     // 0x168
    sead::FixedSizeJQ mSplitterJobPlayerAfterQueue;  // 0x208
    sead::FixedSizeJQ mPushPreCalcJobQueue;          // 0x2a8
    sead::FixedSizeJQ mCharacterControllerJobQueue;  // 0x348
    sead::FixedSizeJQ mAllAfterPreCalcQueue;         // 0x3e8
    sead::FixedSizeJQ _488;                          // 0x488
    sead::FixedSizeJQ _528;                          // 0x528
    sead::FixedSizeJQ _5c8;                          // 0x5c8
    sead::FixedSizeJQ _668;                          // 0x668
    sead::FixedSizeJQ _708;                          // 0x708
    sead::FixedSizeJQ _7a8;                          // 0x7a8
    sead::FixedSizeJQ _848;                          // 0x848
    sead::FixedSizeJQ _8e8;                          // 0x8e8
    sead::FixedSizeJQ _988;                          // 0x988
    sead::FixedSizeJQ _a28;                          // 0xa28
    sead::FixedSizeJQ _ac8;                          // 0xac8

    DelegateJob mControllerJob;                        // 0xb68
    sead::Delegate<MCMgr> mControllerDelegate;         // 0xb80
    DelegateJob mMessageDispatcherJob;                 // 0xba0
    sead::Delegate<MCMgr> mMessageDispatcherDelegate;  // 0xbb8

public:
    u32 mFlags;  // 0xbd8

private:
    u8 _bdc[0xbe0 - 0xbdc];

    sead::SafeArray<ActorPhysicsJob, 64> mJobs;  // 0xbe0
    s32 mNumJobs;                                // 0x1be0
    u32 mNumPushedJobQueues;                     // 0x1be4
    u8 _1be8[0x1c50 - 0x1be8];

public:
    u32 getNumPushedJobQueues() const { return mNumPushedJobQueues; }
};
KSYS_CHECK_SIZE_NX150(MCMgr, 0x1c50);

}  // namespace ksys::frm
