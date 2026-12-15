#pragma once

#include <nn/nex/RootObject.h>
#include <nn/types.h>

namespace nn::nex {

/// Base of the objects that carry a reference count.
class RefCountedObject : public RootObject {
public:
    ~RefCountedObject() override;

private:
    u32 mRefCount;  // 0x08
    bool _0c;       // 0x0c
};

}  // namespace nn::nex
