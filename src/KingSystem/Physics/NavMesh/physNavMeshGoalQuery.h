#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// A nav mesh query request that searches for a goal position. The nav mesh system runs a
/// face-material query around the requested position; the concrete query is still undecompiled, so
/// only the fields written by the actions that submit it are modelled.
class NavMeshGoalQuery {
public:
    virtual ~NavMeshGoalQuery() = default;

    /// Resets the query state so that the request can be re-queued.
    virtual void reset() { mState = 0; }

    /// Called by the nav mesh system for each face around the query point to decide whether the
    /// face is accepted. The body has not been decompiled yet; only its signature is known.
    virtual bool executeNavMeshFaceMaterialAtPosQuery(void* face);

    u8 mState = 0;  // 0x8
    u8 _9 = 0;      // 0x9

    /// The position the query is run around.
    sead::Vector3f mPosition = sead::Vector3f::zero;  // 0xc
    /// The type of the animal the query is run for, taken from the nav mesh character.
    u32 mCharacterType = 0;  // 0x18
    /// The radius of the query around @ref mPosition.
    f32 mRadius = 0;  // 0x1c
    /// The maximum distance within which a face is accepted.
    f32 mMaxDistance = 0;  // 0x20
    /// The kind of query that Havok AI should run.
    s32 mKind = 0x17;  // 0x24
};
KSYS_CHECK_SIZE_NX150(NavMeshGoalQuery, 0x28);

}  // namespace ksys::phys
