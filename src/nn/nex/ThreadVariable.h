#pragma once

#include <nn/nex/ThreadVariableRoot.h>
#include <nn/types.h>

namespace nn::nex {

/// Variable that stores one value per thread.
template <typename T>
class ThreadVariable : public ThreadVariableRoot {
public:
    ~ThreadVariable() override;

    void ResetValues() override;
    void ClearValue() override;
    void ClearValue(u64 index) override;

    /// Returns the value that belongs to the calling thread.
    T& GetRef();

    ThreadVariable<T>& operator=(const T& value);
};

}  // namespace nn::nex
