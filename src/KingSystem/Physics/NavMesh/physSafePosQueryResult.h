#pragma once

#include "KingSystem/Physics/NavMesh/physNavMeshQueryResult.h"

namespace ksys::phys {

/// A safe-position query retains the accepted face, not a copy of its position.
using SafePosQueryResult = NavMeshQueryResult;

}  // namespace ksys::phys
