#pragma once

#include <nn/nex/RefCountedObject.h>
#include <nn/nex/RootObject.h>

namespace nn::nex {

/// Base of the objects whose instance is registered in the instance table of the online core.
class InstanceHolder : public RefCountedObject {
public:
    /// Returns the instance that is held, or nullptr when the holder does not have one yet.
    RootObject* getInstance() const { return mInstance; }

protected:
    RootObject* mInstance;  // 0x10
};

}  // namespace nn::nex
