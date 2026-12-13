#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys::vlt {

/// Interface of the object the layer factory associates with a layer. The concrete type is private
/// to the factory; a handle only needs to be able to detach it when the layer goes away.
class LayerRequest : public sead::IDisposer {
    SEAD_RTTI_BASE(LayerRequest)

public:
    virtual void detach() = 0;
};

}  // namespace ksys::vlt
