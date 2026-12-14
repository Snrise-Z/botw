#pragma once

#include <prim/seadSafeString.h>
#include <thread/seadThread.h>

#include "aal/WorkerTask.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// Worker thread that processes Workertasks that are sent to its message queue.
class WorkerThread : public sead::Thread {
public:
    WorkerThread(const sead::SafeString& name, sead::Heap* heap, s32 priority, s32 stack_size,
                 s32 message_queue_size);
    ~WorkerThread() override;

    /// Send the task to this thread. Returns false if the task could not be queued.
    bool addTask(WorkerTask* task);

protected:
    void calc_(sead::MessageQueue::Element msg) override;

private:
    WorkerTask* mCurrentTask = nullptr;  // 0x100
};

static_assert(sizeof(WorkerThread) == 0x108, "aal::WorkerThread size mismatch");

}  // namespace aal
