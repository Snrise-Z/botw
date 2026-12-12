#pragma once

#include <basis/seadTypes.h>

namespace ksys::tera {

class Scene;

class NodeGroupData {
public:
    // Releases the meshes managed by this node group.
    void release(Scene* scene, u32 flags);
};

}  // namespace ksys::tera
