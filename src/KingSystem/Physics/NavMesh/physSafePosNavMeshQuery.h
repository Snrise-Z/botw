#pragma once

#include "KingSystem/Physics/NavMesh/physSafePosQueryCallback.h"
#include "KingSystem/Physics/NavMesh/physSafePosQueryResult.h"

namespace ksys::phys {

/// Retains the first face the character can safely stand on.
class SafePosNavMeshQuery : public SafePosQueryCallback {
    SEAD_RTTI_OVERRIDE(SafePosNavMeshQuery, SafePosQueryCallback)
public:
    explicit SafePosNavMeshQuery(NavMeshCharacter* character) : SafePosQueryCallback(character) {}
    ~SafePosNavMeshQuery() override;

    bool invoke(NavMeshQueryResult* face, const hkVector4f& start) override;

    SafePosQueryResult mResult;  // 0x38
    f32 mAreaThreshold = 0;      // 0x50
};
KSYS_CHECK_SIZE_NX150(SafePosNavMeshQuery, 0x58);

}  // namespace ksys::phys
