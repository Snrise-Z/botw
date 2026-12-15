#pragma once

// hkBase.h must come first: it defines the HK_* macros used by the other Havok headers.
#include <Havok/Common/Base/hkBase.h>

#include <Havok/Common/Base/Container/Array/hkArray.h>

/// Setup used to create a hkCpuThreadPool. The layout is reconstructed from
/// hkCpuThreadPoolCinfo's constructor and from ksys::phys::havokThreadsStuff_0.
class hkCpuThreadPoolCinfo {
public:
    hkCpuThreadPoolCinfo();

    hkInt32 m_numThreads;        // 0x00
    hkArray<hkInt32> m_coreIds;  // 0x08
    hkInt32 m_threadStackSize;   // 0x18
    hkInt32 m_threadPriority;    // 0x1c
    const char* m_threadName;    // 0x20
};
