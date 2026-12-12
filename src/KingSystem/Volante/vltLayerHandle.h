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
    gsys::Layer3D* mLayer3D = nullptr;  // 0x08
    bool _10 = true;                    // 0x10
    void* _18 = nullptr;                // 0x18
};

}  // namespace ksys::vlt
