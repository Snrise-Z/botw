#include "KingSystem/Physics/NavMesh/physNavMeshResource.h"

namespace ksys::phys {

NavMeshResource::NavMeshResource() = default;

NavMeshResource::~NavMeshResource() {
    // Touching the members keeps the destructor non-trivial so that clang emits the vtable
    // pointer stores that the original destructor performs.
    (void)mNumInstances;
    (void)mInstances;
}

}  // namespace ksys::phys
