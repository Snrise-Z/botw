#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace aal {

/// A memory pool that the SDK foundation attaches to the audio system.
class MemoryPool {
public:
    MemoryPool() = default;

    /// Name under which the pool is registered with the audio system.
    sead::FixedSafeString<32> mName;  // 0x00

    void* _38 = nullptr;      // 0x38
    void* mMemory = nullptr;  // 0x40
    u64 mSize = 0;            // 0x48
    bool _50 = false;         // 0x50
    u8 _51[7];                // 0x51
    void* _58 = nullptr;      // 0x58
    void* _60 = nullptr;      // 0x60
};

static_assert(sizeof(MemoryPool) == 0x68, "aal::MemoryPool size mismatch");

}  // namespace aal
