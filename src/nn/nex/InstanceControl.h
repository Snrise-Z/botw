#pragma once

#include <nn/nex/InstanceHolder.h>
#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Registration of an instance that may exist once per thread context.
///
/// A control object registers itself in the instance table of the online core when it is built and
/// unregisters itself when it is destroyed. It holds the instance it delegates to.
class InstanceControl : public RootObject {
public:
    ~InstanceControl() override;

    /// Sets the object that holds the instance this control delegates to.
    void SetDelegatorInstance(void* holder);

    /// Returns the holder of the instance this control delegates to.
    InstanceHolder* getHolder() const { return mHolder; }

private:
    u32 mContextIndex;        // 0x08
    u32 mInstanceType;        // 0x0c
    InstanceHolder* mHolder;  // 0x10
    bool mRegistered;         // 0x18
};

}  // namespace nn::nex
