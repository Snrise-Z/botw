#pragma once

#include <basis/seadTypes.h>

namespace ksys::tera {

struct ImageResourceHandle;

// An element of a ResourceHolder's resource list.
class HeldResource {
public:
    ImageResourceHandle* getHandle() const;  // 0x710110860c
    void* getUnit() const;                   // 0x7101107760

    u8 _0[0x20];                   // 0x00
    ImageResourceHandle* mHandle;  // 0x20
    void* mUnit;                   // 0x28
};

}  // namespace ksys::tera
