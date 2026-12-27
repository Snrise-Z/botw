#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace gsys {

/// A small wrapper around a sead::Heap that invalidates itself when an allocation fails.
class MemAllocator {
public:
    explicit MemAllocator(sead::Heap* heap) : mHeap(heap) {}

    void* tryAlloc(size_t size, u32 alignment);

private:
    sead::Heap* mHeap;  // 0x0
};

}  // namespace gsys
