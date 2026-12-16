#pragma once

#include <nn/types.h>

namespace nn::nex {

class InstanceControl;

/// The instances of one thread context, one slot per instance type.
class InstantiationContext {
public:
    /// Number of instance types that fit in one context.
    static constexpr u32 kNumInstanceTypes = 15;

    virtual ~InstantiationContext();

protected:
    InstanceControl* mInstances[kNumInstanceTypes];  // 0x08
};

}  // namespace nn::nex
