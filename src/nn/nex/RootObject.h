#pragma once

#include <cstddef>

namespace nn::nex {

class RootObject {
public:
    static void* operator new(std::size_t size);
    static void operator delete(void* ptr);

    virtual ~RootObject();
};

}  // namespace nn::nex
