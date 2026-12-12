#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

/// A nav-mesh edge reference produced by the Havok AI nav-mesh query system.
///
/// The Havok AI library is still undecompiled, so only the members used by decompiled code are
/// modelled here.
struct NavMeshEdge {
    /// Havok AI edge record. An opposite face index of -1 marks a boundary edge.
    struct Edge {
        s32 mFaceIndex;          // 0x00
        s32 mOppositeEdgeIndex;  // 0x04
        s32 mOppositeFaceIndex;  // 0x08
        s32 mPrevEdgeIndex;      // 0x0c
        s32 mNextEdgeIndex;      // 0x10
    };

    void* mNavMesh;  // 0x00
    Edge* mEdge;     // 0x08
    void* mLock;     // 0x10
};
KSYS_CHECK_SIZE_NX150(NavMeshEdge, 0x18);
KSYS_CHECK_SIZE_NX150(NavMeshEdge::Edge, 0x14);

/// Fills in the geometry of the nav-mesh edge: its two vertices, the closest point, the direction
/// along the edge, the distance to the query point and the edge normal. The last parameter is an
/// optional vector output. Undecompiled nav-mesh helper.
void getNavMeshEdgeGeometry(const NavMeshEdge& edge, sead::Vector3f* vertex0,
                            sead::Vector3f* vertex1, sead::Vector3f* closest,
                            sead::Vector3f* direction, f32* distance, sead::Vector3f* normal,
                            sead::Vector3f* maybeNormal);

}  // namespace ksys::phys
