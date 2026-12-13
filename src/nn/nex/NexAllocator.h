#pragma once

#include <cstddef>

#include <nn/nex/MemoryManager.h>

namespace nn::nex {

template <typename T>
class NexAllocator {
public:
    using value_type = T;

    NexAllocator() = default;
    template <typename U>
    NexAllocator(const NexAllocator<U>&) {}

    T* allocate(std::size_t n) { return static_cast<T*>(MemoryManager::Allocate(n * sizeof(T))); }
    void deallocate(T* ptr, std::size_t) { MemoryManager::Free(ptr); }
};

}  // namespace nn::nex
