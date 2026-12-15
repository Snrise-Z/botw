#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Base of the variables that keep a separate value for each thread.
class ThreadVariableRoot : public RootObject {
public:
    ~ThreadVariableRoot() override;

    virtual void ResetValues();
    virtual void ClearValue();
    virtual void ClearValue(u64 index);
};

}  // namespace nn::nex
