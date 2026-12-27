#pragma once

#include <limits>
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPath.h"

namespace ksys::phys {

/// Accumulates the area of visited faces until there is enough space to spawn the character.
class NavMeshAreaSearchQuery : public NavMeshQueryRequestPath {
public:
    bool invoke(NavMeshQueryResult* face, const hkVector4f& start) override;

    s32 mCharacterType = 1;
    f32 mArea = 0;
    f32 mAreaThreshold = 0;
    sead::Vector3f mResultPosition =
        sead::Vector3f(std::numeric_limits<f32>::quiet_NaN(), std::numeric_limits<f32>::quiet_NaN(),
                       std::numeric_limits<f32>::quiet_NaN());
};
KSYS_CHECK_SIZE_NX150(NavMeshAreaSearchQuery, 0x50);

}  // namespace ksys::phys
