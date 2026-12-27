#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/Physics/NavMesh/physNavMeshQueryResult.h"

namespace ksys::phys {
class NavMeshCharacter;
}

namespace uking::ai {

/// Finds a traversable face near a point, preferring one with sufficient area.
class NavMeshFaceQueryFilter : public sead::IDelegate1R<void*, bool> {
public:
    bool invoke(void* face) override;

    ksys::phys::NavMeshCharacter* mCharacter;
    ksys::phys::NavMeshQueryResult mFace;
    f32 mMinArea;
};
KSYS_CHECK_SIZE_NX150(NavMeshFaceQueryFilter, 0x30);

}  // namespace uking::ai
