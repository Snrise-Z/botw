#pragma once

#include <basis/seadTypes.h>
#include <limits>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class NavMeshCharacter;

/// Result of a safe-position nav mesh query. The constructor (0x7100f7e9f0) has not been
/// decompiled yet; only its size is known.
class SafePosQueryResult {
public:
    SafePosQueryResult();

    void* _0{};   // 0x0
    s32 mId;      // 0x8
    void* _10{};  // 0x10
};
KSYS_CHECK_SIZE_NX150(SafePosQueryResult, 0x18);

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

/// The interface the nav mesh system calls back into while it runs the query.
class SafePosQueryCallback {
public:
    /// Called for the faces around the query point; returns whether the face was accepted.
    virtual bool acceptFace(void* face);
    /// Called once the query has finished.
    virtual void onQueryFinished();
    /// Called when the query is reset.
    virtual bool onReset();
};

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
