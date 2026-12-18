#pragma once

#include <limits>
#include <math/seadVector.h>
#include "KingSystem/Physics/NavMesh/physSafePosQueryBase.h"
#include "KingSystem/Physics/NavMesh/physSafePosQueryCallback.h"
#include "KingSystem/Physics/NavMesh/physSafePosQueryResult.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class NavMeshCharacter;

/// A nav mesh query request that searches for a safe position for the character to stand on,
/// rejecting faces that the query does not accept. The class has not been decompiled yet; only
/// the fields used by the action are modelled.
class SafePosNavMeshQuery : public SafePosQueryBase, public SafePosQueryCallback {
    SEAD_RTTI_OVERRIDE(SafePosNavMeshQuery, SafePosQueryBase)
public:
    explicit SafePosNavMeshQuery(NavMeshCharacter* nav_mesh)
        : mPosition(std::numeric_limits<f32>::quiet_NaN(), std::numeric_limits<f32>::quiet_NaN(),
                    std::numeric_limits<f32>::quiet_NaN()) {
        mNavMeshCharacter = nav_mesh;
    }

    ~SafePosNavMeshQuery() override;

    /// Called by the nav mesh system to decide whether a face around the query point is safe.
    virtual bool isFaceSafe(void* face);
    /// The number of faces the query has collected so far.
    virtual s32 getFaceCount();

    sead::Vector3f mPosition;    // 0x20
    f32 mRadius = 0;             // 0x2c
    bool mFlag = false;          // 0x30
    SafePosQueryResult mResult;  // 0x38
    f32 mAreaThreshold = 0;      // 0x50
};
KSYS_CHECK_SIZE_NX150(SafePosNavMeshQuery, 0x58);

}  // namespace ksys::phys
