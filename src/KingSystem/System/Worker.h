#pragma once

#include <mc/seadWorker.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

/// A sead worker thread that drives Havok's job scheduler: on every process request it runs the
/// Havok jobs queued for this thread and, on shutdown, releases the Havok thread it created.
class Worker : public sead::Worker {
public:
    Worker(sead::WorkerMgr* mgr, u32 num_jobs, s32 stack_size, s32 priority);
    ~Worker() override;

    /// Queues a shutdown request for this worker and asks its thread to quit.
    void requestFinish();

protected:
    void calc_(sead::MessageQueue::Element msg) override;
    void proc_() override;

private:
    /// Sent to ask the worker to destroy its Havok thread and stop running Havok jobs.
    static constexpr sead::MessageQueue::Element cMsg_Shutdown = 2;

    static constexpr u8 cFlag_RunJobs = 1 << 0;
    static constexpr u8 cFlag_Shutdown = 1 << 1;

    u8 mFlags = cFlag_RunJobs;  // 0x180
    s32 mHavokJobState = -1;    // 0x184
};
KSYS_CHECK_SIZE_NX150(Worker, 0x188);

}  // namespace ksys
