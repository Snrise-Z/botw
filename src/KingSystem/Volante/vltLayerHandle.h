#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Layer3D;
}  // namespace gsys

namespace ksys::vlt {

/// Interface of the object the layer factory associates with a layer. The concrete type is private
/// to the factory; a handle only needs to be able to detach it when the layer goes away.
class LayerRequest : public sead::IDisposer {
    SEAD_RTTI_BASE(LayerRequest)

public:
    virtual void detach() = 0;
};

class LayerHandle {
public:
    LayerHandle();
    virtual ~LayerHandle();

    /// Associates a factory request with this handle.
    virtual void setRequest(LayerRequest* request);

private:
    gsys::Layer3D* mLayer3D = nullptr;  // 0x08
    bool _10 = true;                    // 0x10
    LayerRequest* mRequest = nullptr;   // 0x18
};
KSYS_CHECK_SIZE_NX150(LayerHandle, 0x20);

}  // namespace ksys::vlt
