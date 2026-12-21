#include "KingSystem/Framework/frmPushPreCalcJob.h"

#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Framework/frmMCMgr.h"

namespace ksys::frm {

PushPreCalcJob::~PushPreCalcJob() = default;

void PushPreCalcJob::invoke() {
    sead::FixedSizeJQ* queue;
    if (mJobType == act::JobType::PreCalc) {
        queue = &MCMgr::instance()->mJobQueue;
    } else if (mJobType == act::JobType::Calc2) {
        queue = &MCMgr::instance()->mJobQueues[0];
    } else {
        queue = &MCMgr::instance()->mJobQueues[4];
    }

    queue->clear();

    act::BaseProcMgr* base_proc_mgr = act::BaseProcMgr::instance();
    base_proc_mgr->setPushingJobs(true);
    base_proc_mgr->pushPreCalcJobs(queue, act::JobType::PreCalc, u8(mJobType),
                                   mJobType == act::JobType::PreCalc, false);
}

}  // namespace ksys::frm
