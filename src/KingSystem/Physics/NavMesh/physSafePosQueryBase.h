#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class NavMeshCharacter;

/// Base of a safe-position query that tracks the character the query is run for.
class SafePosQueryBase {
public:
    virtual ~SafePosQueryBase() = default;
    /// Resets the query state.
    virtual void reset() { mState = 0; }
    /// Collects the nav mesh faces around the query point.
    virtual void collectFaces(void* face);

    SEAD_RTTI_BASE(SafePosQueryBase)

    u8 mState = 0;  // 0x8
    u8 _9 = 0;      // 0x9
    /// The nav mesh character the query searches a safe position for.
    NavMeshCharacter* mNavMeshCharacter;  // 0x10
};
KSYS_CHECK_SIZE_NX150(SafePosQueryBase, 0x18);

}  // namespace ksys::phys
