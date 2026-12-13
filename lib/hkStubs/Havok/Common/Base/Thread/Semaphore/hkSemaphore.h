#pragma once

#include <nn/os.h>

/// A semaphore used internally by the Havok thread pool.
class hkSemaphore {
public:
    hkSemaphore(int initialCount, int maxCount, int unk = 0);

private:
    nn::os::SemaphoreType mSemaphore;
};
