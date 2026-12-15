#pragma once

#include <Havok/Common/Base/Container/Array/hkArray.h>
#include <Havok/Common/Base/hkBase.h>

/// Setup used to create a Havok job queue. The layout is reconstructed from hkJobQueueHwSetup's
/// constructor and from ksys::phys::havokThreadsStuff_0.
struct hkJobQueueHwSetup {
    /// Per-thread job queue data; each entry owns an array of core ids.
    struct QueueConfig {
        hkArray<hkInt32> m_coreIds;  // 0x00
    };

    hkJobQueueHwSetup();

    hkInt32 m_numThreads;           // 0x00
    hkBool _4;                      // 0x04
    hkInt32 _8;                     // 0x08
    hkInt32 m_numHardwareThreads;   // 0x0c
    hkArray<QueueConfig> m_queues;  // 0x10
    hkInt32 m_numJobTypes;          // 0x20
};

/// A queue of Havok jobs processed by the worker threads of a thread pool.
class hkJobQueue {
public:
    hkJobQueue(hkJobQueueHwSetup* setup);
    ~hkJobQueue();

private:
    hkUint8 _00[0x340];
};
