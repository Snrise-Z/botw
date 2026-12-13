#pragma once

#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {

class MemoryProfiler {
    SEAD_SINGLETON_DISPOSER(MemoryProfiler)
    MemoryProfiler() = default;

public:
    void init(sead::Heap* heap);

    sead::Heap* mHeap{};  // 0x20
    void* _28{};          // 0x28
    void* _30{};          // 0x30
};
KSYS_CHECK_SIZE_NX150(MemoryProfiler, 0x38);

}  // namespace ksys
