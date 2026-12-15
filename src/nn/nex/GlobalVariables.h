#pragma once

#include <cstddef>
#include <cstdint>

namespace nn::nex {

class GlobalVariables {
public:
    static void AcquireInstance();
    static void ReleaseInstance();

    static void* (*s_Allocate)(std::size_t);
    static void (*s_Free)(void*);
    static std::int32_t s_IsInitialized;
};

}  // namespace nn::nex
