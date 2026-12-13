#pragma once

namespace ksys::phys {

/// Base of a nav-mesh query request that tracks the accumulated path length.
class NavMeshQueryRequestPath {
public:
    virtual ~NavMeshQueryRequestPath() = default;
};

}  // namespace ksys::phys
