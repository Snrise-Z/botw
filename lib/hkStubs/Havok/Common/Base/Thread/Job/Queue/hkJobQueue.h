#pragma once

#include <Havok/Common/Base/Thread/Job/Queue/hkJobQueueHwSetup.h>

/// A queue of Havok jobs processed by the worker threads of a thread pool.
class hkJobQueue {
public:
    hkJobQueue(hkJobQueueHwSetup* setup);
    ~hkJobQueue();

private:
    hkUint8 _00[0x340];
};
