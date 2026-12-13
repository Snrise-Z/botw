#pragma once

#include <cstddef>

namespace nn::nex {

class MemoryManager {
public:
    static void* Allocate(std::size_t size);
    static void Free(void* ptr);
};

}  // namespace nn::nex
