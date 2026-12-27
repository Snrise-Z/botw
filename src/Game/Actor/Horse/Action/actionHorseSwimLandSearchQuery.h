#pragma once

#include "KingSystem/Physics/NavMesh/physSafePosQueryCallback.h"
#include "KingSystem/Physics/NavMesh/physSafePosQueryResult.h"

namespace uking::action {

/// Searches for a face large and level enough for a swimming horse to climb ashore.
class HorseSwimLandSearchQuery : public ksys::phys::SafePosQueryCallback {
    SEAD_RTTI_OVERRIDE(HorseSwimLandSearchQuery, ksys::phys::SafePosQueryCallback)
public:
    explicit HorseSwimLandSearchQuery(ksys::phys::NavMeshCharacter* character)
        : SafePosQueryCallback(character) {}
    ~HorseSwimLandSearchQuery() override;

    bool invoke(ksys::phys::NavMeshQueryResult* face, const hkVector4f& start) override;

    f32 mMinArea = 0.0f;
    f32 mNormalCos = 0.0f;
    ksys::phys::SafePosQueryResult mResult;
};
KSYS_CHECK_SIZE_NX150(HorseSwimLandSearchQuery, 0x58);

}  // namespace uking::action
