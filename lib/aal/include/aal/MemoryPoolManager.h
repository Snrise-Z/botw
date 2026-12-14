#pragma once

#include <basis/seadTypes.h>

namespace sead {
class CriticalSection;
}

namespace aal {

class MemoryPool;

/// Owns the memory pools that back the audio system's allocations.
class MemoryPoolManager {
public:
    MemoryPoolManager();
    ~MemoryPoolManager();

    void requestAttachMemoryPool(MemoryPool* pool);
    void requestAttachMemoryPool(MemoryPool* pool, void* memory, u64 size);
    bool requestDetachMemoryPool(MemoryPool* pool);
    bool waitForDetachMemoryPool(MemoryPool* pool);

    void flushMemoryPoolAcquireRequest();
    void flushMemoryPoolReleaseRequest();
};

}  // namespace aal
