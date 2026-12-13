#pragma once

#include <basis/seadTypes.h>

namespace ksys::phys {

/// Base of a nav-mesh query request: a task that is submitted to the Havok AI system.
class NavMeshQueryRequestBase {
public:
    virtual ~NavMeshQueryRequestBase() = default;

    u8 mState = 0;  // 0x8
    u8 _9 = 0;
};

}  // namespace ksys::phys
