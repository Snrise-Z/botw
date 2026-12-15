#pragma once

// hkBase.h must come first: it defines the HK_* macros used by the other Havok headers.
#include <Havok/Common/Base/hkBase.h>

#include <Havok/Common/Base/Container/Array/hkArray.h>

/// Setup used to create a Havok job queue. The layout is reconstructed from
/// hkJobQueueHwSetup's constructor and from ksys::phys::havokThreadsStuff_0.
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
