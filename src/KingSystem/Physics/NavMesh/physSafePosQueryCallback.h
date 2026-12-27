#pragma once

#include <limits>
#include "KingSystem/Physics/NavMesh/physNavMeshQueryRequestPath.h"
#include "KingSystem/Physics/NavMesh/physSafePosQueryBase.h"

namespace ksys::phys {

/// Runs a face search with the character's clearance and delegates acceptance to the action.
class SafePosQueryCallback : public SafePosQueryBase, public NavMeshFaceCallback {
    SEAD_RTTI_OVERRIDE(SafePosQueryCallback, SafePosQueryBase)
public:
    explicit SafePosQueryCallback(NavMeshCharacter* character) : SafePosQueryBase(character) {}

    void execute(HavokAI* havok_ai) override;
    bool invoke(NavMeshQueryResult* face, const hkVector4f& start) override = 0;
    NavMeshFaceCallback* clone(sead::Heap* heap) const override;

    /// With no explicit search position, the query starts at the character's current position.
    sead::Vector3f mPosition =
        sead::Vector3f(std::numeric_limits<f32>::quiet_NaN(), std::numeric_limits<f32>::quiet_NaN(),
                       std::numeric_limits<f32>::quiet_NaN());
    f32 mRadius = 0;
    bool mUseFilter = false;
};
KSYS_CHECK_SIZE_NX150(SafePosQueryCallback, 0x38);

}  // namespace ksys::phys
