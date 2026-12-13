#pragma once

#include <limits>
#include <math/seadVector.h>
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestBase.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPath.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// A nav-mesh query request submitted to HavokAI. The exact semantics of the fields are
/// determined by the concrete query that is being run.
class NavMeshQueryRequest : public NavMeshQueryRequestBase, public NavMeshQueryRequestPath {
public:
    NavMeshQueryRequest() {}
    ~NavMeshQueryRequest() override = default;

    sead::Vector3f mPosition = sead::Vector3f::zero;  // 0x18
    f32 mRadius = 0;                                  // 0x24
    f32 mCharacterRadius = 0;                         // 0x28
    s8 mFlag = -1;                                    // 0x2c
    f32 mSpeed = 0;                                   // 0x30
    s32 mKind = 1;                                    // 0x34
    f32 mDistance = 0;                                // 0x38
    f32 mMaxDistance = 0;                             // 0x3c
    sead::Vector3f mResultPosition =
        sead::Vector3f(std::numeric_limits<f32>::quiet_NaN(), std::numeric_limits<f32>::quiet_NaN(),
                       std::numeric_limits<f32>::quiet_NaN());  // 0x40
};
KSYS_CHECK_SIZE_NX150(NavMeshQueryRequest, 0x50);

}  // namespace ksys::phys
