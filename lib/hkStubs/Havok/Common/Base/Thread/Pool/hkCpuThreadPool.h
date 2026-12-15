#pragma once

// hkBase.h must come first: it defines the HK_* macros used by the other Havok headers.
#include <Havok/Common/Base/hkBase.h>

#include <Havok/Common/Base/Thread/Pool/hkCpuThreadPoolCinfo.h>
#include <Havok/Common/Base/Thread/Pool/hkThreadPool.h>
#include <Havok/Common/Base/Thread/Thread/hkThread.h>

// The layout below is reconstructed from hkCpuThreadPool's constructor and destructor. Only the
// members needed by ksys::phys::HavokWorkerThreadPool are named.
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
