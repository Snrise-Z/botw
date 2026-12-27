#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequest.h"

namespace ksys::phys {

class NavMeshCharacter;

/// Character-owned queries support RTTI so the action can retrieve its own request.
class SafePosQueryBase : public NavMeshQueryRequest {
    SEAD_RTTI_BASE(SafePosQueryBase)
public:
    explicit SafePosQueryBase(NavMeshCharacter* character) : mNavMeshCharacter(character) {}

    NavMeshCharacter* mNavMeshCharacter;
};
KSYS_CHECK_SIZE_NX150(SafePosQueryBase, 0x18);

}  // namespace ksys::phys
