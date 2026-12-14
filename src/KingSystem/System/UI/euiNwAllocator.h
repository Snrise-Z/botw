#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Pane;

/// Hands nn::ui2d the functions it should allocate its resources through.
void Initialize(void* (*allocate)(unsigned long, unsigned long, void*),
                void (*deallocate)(void*, void*), void* user_data);
}  // namespace nn::ui2d

namespace eui {
/// Returns the heap through which nn::ui2d routes its allocations.
sead::Heap* GetNwAllocatorHeap();

/// Allocator that the nn::ui2d library routes its allocations through while the UI is being
/// set up. The allocation hooks are handed to nn::ui2d, which allocates the UI resources
/// through the heap selected by initialize().
class NwAllocator {
public:
    static void initialize(sead::Heap* heap);
    static void finalize();

    static void* ui2dAllocateFunction(u64 size, u64 alignment, void* user_data);
    static void ui2dDeallocateFunction(void* ptr, void* user_data);
};

}  // namespace eui
