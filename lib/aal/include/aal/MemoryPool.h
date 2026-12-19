#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <prim/seadSafeString.h>

#include <nn/audio.h>

namespace aal {

/// A memory pool that the SDK audio renderer attaches to the audio system.
class MemoryPool {
public:
    MemoryPool() = default;

    /// Name under which the pool is registered with the audio system.
    sead::FixedSafeString<32> mName;  // 0x00

    /// Opaque handle of the SDK audio memory pool backing this pool, if any.
    void* mMemoryPoolHandle = nullptr;  // 0x38
    void* mMemory = nullptr;            // 0x40
    u64 mSize = 0;                      // 0x48
    bool mAttached = false;             // 0x50
    u8 _51[7];                          // 0x51

    /// Node used to link the pool into a MemoryPoolManager request list.
    sead::ListNode mListNode;  // 0x58

    /// Typed view of mMemoryPoolHandle for the nn::audio memory pool API.
    nn::audio::MemoryPoolType* getMemoryPoolType() {
        return reinterpret_cast<nn::audio::MemoryPoolType*>(&mMemoryPoolHandle);
    }
};

static_assert(sizeof(MemoryPool) == 0x68, "aal::MemoryPool size mismatch");

}  // namespace aal
