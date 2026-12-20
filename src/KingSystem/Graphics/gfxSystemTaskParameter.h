#pragma once

#include <basis/seadTypes.h>
#include <framework/seadTaskParameter.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::gfx {

/// The task parameter that carries the heaps the gsys system task is created with.
class SystemTaskParameter : public sead::TaskParameter {
    SEAD_RTTI_OVERRIDE(SystemTaskParameter, sead::TaskParameter)

public:
    SystemTaskParameter(sead::Heap* heap, sead::Heap* debug_heap, bool enable_debug_heap)
        : mHeap(heap), mDebugHeap(debug_heap), mEnableDebugHeap(enable_debug_heap) {}

    sead::Heap* mHeap;       // 0x08
    sead::Heap* mDebugHeap;  // 0x10
    bool mEnableDebugHeap;   // 0x18
};
KSYS_CHECK_SIZE_NX150(SystemTaskParameter, 0x20);

}  // namespace ksys::gfx
