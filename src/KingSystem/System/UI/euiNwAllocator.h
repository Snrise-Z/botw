#pragma once

#include <basis/seadTypes.h>

namespace eui {

/// Allocator hooks handed to nn::ui2d so that it allocates from the game's heaps.
class NwAllocator {
public:
    static void* ui2dAllocateFunction(u64 size, u64 alignment, void* user_data);
    static void ui2dDeallocateFunction(void* ptr, void* user_data);
};

}  // namespace eui
