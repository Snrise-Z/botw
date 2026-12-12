#pragma once

#include <basis/seadTypes.h>

namespace gsys {
class Layer3D;
}  // namespace gsys

namespace ksys::vlt {

class LayerHandle {
public:
    LayerHandle();
    virtual ~LayerHandle();

private:
    gsys::Layer3D* mLayer3D = nullptr;
    bool _10 = true;
    /// Polymorphic object owned by this handle; ~LayerHandle releases it through its vtable.
    void* _18 = nullptr;
};

}  // namespace ksys::vlt
