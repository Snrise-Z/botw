#pragma once

#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequest.h"

class hkVector4f;

namespace ksys::phys {

class NavMeshQueryResult;

/// The traversal supplies each face and the point on the nav mesh from which it started.
using NavMeshFaceCallback = sead::IDelegate2R<NavMeshQueryResult*, const hkVector4f&, bool>;

/// Collects connected faces around a point, optionally accounting for character clearance.
class NavMeshQueryRequestPath : public NavMeshQueryRequest, public NavMeshFaceCallback {
public:
    void execute(HavokAI* havok_ai) override;
    bool invoke(NavMeshQueryResult* face, const hkVector4f& start) override = 0;
    NavMeshFaceCallback* clone(sead::Heap* heap) const override;

    sead::Vector3f mPosition = sead::Vector3f::zero;
    f32 mRadius = 0;
    f32 mCharacterRadius = 0;
    s8 mUseFilter = -1;
    f32 mSearchDistance = 0;
};
KSYS_CHECK_SIZE_NX150(NavMeshQueryRequestPath, 0x38);

}  // namespace ksys::phys
