#include "gsys/gsysMemAllocator.h"

#include <heap/seadHeap.h>

namespace gsys {

void* MemAllocator::tryAlloc(size_t size, u32 alignment) {
    void* ptr = mHeap->tryAlloc(size, alignment);
    if (!ptr)
        mHeap = nullptr;
    return ptr;
}

}  // namespace gsys
