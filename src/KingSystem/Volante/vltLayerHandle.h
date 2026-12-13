#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Volante/vltLayerRequest.h"

namespace gsys {
class Layer3D;
}  // namespace gsys

namespace ksys::vlt {

class LayerHandle {
public:
    LayerHandle();
    virtual ~LayerHandle();

    /// Associates a factory request with this handle.
    virtual void setRequest(LayerRequest* request);

private:
    gsys::Layer3D* mLayer3D = nullptr;  // 0x08
    /// Set by the constructor, but not read by any decompiled code.
    bool mIsValid = true;              // 0x10
    LayerRequest* mRequest = nullptr;  // 0x18
};
KSYS_CHECK_SIZE_NX150(LayerHandle, 0x20);

}  // namespace ksys::vlt
