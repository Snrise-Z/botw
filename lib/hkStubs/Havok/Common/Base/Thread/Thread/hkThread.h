#pragma once

#include <nn/os.h>

// hkBase.h must come first: it defines the HK_* macros used by the other Havok headers.
#include <Havok/Common/Base/hkBase.h>

#include <Havok/Common/Base/Thread/Semaphore/hkSemaphore.h>

class hkCpuThreadPool;
class hkJobQueue;

/// A Havok worker thread.
class hkThread : public nn::os::ThreadType {
public:
    hkThread();
    ~hkThread();

    /// The underlying OS thread.
    nn::os::ThreadType* getThread();

    /// The pool this thread belongs to.
    hkCpuThreadPool* getThreadPool() const { return mThreadPool; }

    /// The queue of Havok jobs currently assigned to this thread.
    hkJobQueue* getJobQueue() const { return mJobQueue; }
    void setJobQueue(hkJobQueue* queue) { mJobQueue = queue; }

private:
    void* mStack;                  // 0x1c0
    hkUint64 mStackSize;           // 0x1c8
    hkInt32 mId;                   // 0x1d0
    hkInt32 mCoreId;               // 0x1d4
    hkUint16 mState;               // 0x1d8
    hkUint8 mReserved1da[6];       // 0x1da
    hkSemaphore mSemaphore;        // 0x1e0
    void* mTaskQueue;              // 0x208
    void* mResultQueue;            // 0x210
    hkJobQueue* mJobQueue;         // 0x218
    hkCpuThreadPool* mThreadPool;  // 0x220
};
static_assert(sizeof(hkThread) == 0x228, "Wrong size");
