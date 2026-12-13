#pragma once

// hkBase.h must come first: it defines the HK_* macros used by the other Havok headers.
#include <Havok/Common/Base/hkBase.h>

#include <Havok/Common/Base/Object/hkReferencedObject.h>
#include <nn/os.h>

class hkCpuThreadPool;
class hkCpuThreadPoolCinfo;
class hkJobQueue;

// The layout below is reconstructed from hkCpuThreadPool's constructor and destructor. Only the
// members needed by ksys::phys::HavokWorkerThreadPool are named.

/// A semaphore used internally by the Havok thread pool.
class hkSemaphore {
public:
    hkSemaphore(int initialCount, int maxCount, int unk = 0);

private:
    nn::os::SemaphoreType mSemaphore;
};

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

/// Base class for the Havok thread pools.
class hkThreadPool : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkThreadPool)

    virtual ~hkThreadPool() = default;
};

/// A pool of worker threads that process Havok jobs on the CPU.
class hkCpuThreadPool : public hkThreadPool {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkCpuThreadPool)

    static constexpr int cMaxThreads = 12;

    hkCpuThreadPool(hkCpuThreadPoolCinfo* cinfo, int unk);
    ~hkCpuThreadPool() override;

    hkThread& getThread(int index) { return mThreads[index]; }

private:
    void* mUserData;                   // 0x10
    hkThread mThreads[cMaxThreads];    // 0x18
    hkJobQueue* mJobQueue;             // 0x19f8
    hkSemaphore mCompletionSemaphore;  // 0x1a00
    hkInt32 mNumThreads;               // 0x1a28
    hkInt32 mThreadPriority;           // 0x1a2c
    hkUint16 mFlags;                   // 0x1a30
    void* mThreadStack;                // 0x1a38
    hkInt32 mThreadStackSize;          // 0x1a40
};
static_assert(sizeof(hkCpuThreadPool) == 0x1a48, "Wrong size");
