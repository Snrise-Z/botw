#pragma once

#include <math/seadVector.h>
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequest.h"

namespace ksys::phys {

/// Resolves a goal position against the nav mesh and records the type of the resulting face.
class NavMeshGoalQuery : public NavMeshQueryRequest {
public:
    void execute(HavokAI* havok_ai) override;

    sead::Vector3f mPosition = sead::Vector3f::zero;  // 0xc
    u32 mCharacterType = 0;                           // 0x18
    f32 mRadius = 0;                                  // 0x1c
    f32 mMaxDistance = 0;                             // 0x20
    s32 mKind = 0x17;                                 // 0x24
};
KSYS_CHECK_SIZE_NX150(NavMeshGoalQuery, 0x28);

}  // namespace ksys::phys
