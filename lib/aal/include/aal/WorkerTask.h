#pragma once

#include <basis/seadTypes.h>
#include <thread/seadAtomic.h>

namespace aal {

/// A unit of work submitted to a WorkerThread.
class WorkerTask {
public:
    WorkerTask() = default;
    virtual ~WorkerTask() = default;

    /// Entry point of the task, invoked by the worker thread.
    virtual void workerThreadProc_(bool canceled) = 0;

    /// Called by the worker thread once the task has been processed.
    virtual void audioFrameProcess_() = 0;

    void addRef() { mRefCount.fetchAdd(1); }
    void release() { mRefCount.fetchSub(1); }
    s32 getRefCount() const { return mRefCount; }

private:
    sead::Atomic<s32> mRefCount = 0;  // 0x08
};

}  // namespace aal
