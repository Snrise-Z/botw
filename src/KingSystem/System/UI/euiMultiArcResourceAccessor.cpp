#include "KingSystem/System/UI/euiMultiArcResourceAccessor.h"

#include <cstddef>
#include <nn/ui2d/ui2d_Layout.h>
#include <prim/seadSafeString.h>

namespace eui {

namespace {

/// Allocates a block of memory in the layout's memory pool. The SDK header declares
/// nn::ui2d::Layout::AllocateMemory as returning void, but it returns the allocated memory.
void* allocateLayoutMemory(size_t size, size_t alignment) {
    typedef void (*AllocateDeclared)(size_t, size_t);
    typedef void* (*AllocateFunction)(size_t, size_t);
    AllocateFunction allocate = reinterpret_cast<AllocateFunction>(
        static_cast<AllocateDeclared>(&nn::ui2d::Layout::AllocateMemory));
    return allocate(size, alignment);
}

}  // namespace

// NON_MATCHING: the compiler keeps the texture info's vtable pointer and the -1 sentinel in a
// different pair of temporaries and emits their stores in the opposite order; the stores, the
// calls and the control flow are identical.
MultiArcResourceAccessor::TextureLink::TextureLink(const char* name) : mName(nullptr) {
    sead::SafeString name_str(name);
    const s32 length = name_str.calcLength();

    char* buffer = static_cast<char*>(allocateLayoutMemory(length + 1, 4));
    mName = buffer;

    sead::BufferedSafeString buffer_str(buffer, length + 1);
    buffer_str.copy(name_str);
}

}  // namespace eui
