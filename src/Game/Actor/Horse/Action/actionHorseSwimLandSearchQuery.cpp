#include "Game/Actor/Horse/Action/actionHorseSwimLandSearchQuery.h"

#include <limits>
#include <math/seadMathCalcCommon.h>
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

HorseSwimLandSearchQuery::~HorseSwimLandSearchQuery() = default;

// NON_MATCHING: The filter result is saved before preparing the false return value.
bool HorseSwimLandSearchQuery::invoke(ksys::phys::NavMeshQueryResult* face,
                                      const hkVector4f& start) {
    auto normal = sead::Vector3f::zero;
    const f32 area = ksys::phys::getNavMeshFaceArea(face, &normal);
    if (!(area > mMinArea && normal.y > mNormalCos))
        return false;

    sead::Vector3f centroid;
    ksys::phys::getNavMeshFaceCentroid(face, &centroid);
    auto* nav_mesh = mNavMeshCharacter;
    auto* filter = nav_mesh->mFaceFilter;
    const auto character_type = nav_mesh->mCharacterType;
    const auto type = ksys::phys::getNavMeshFaceType(face);
    bool safe;
    if (filter) {
        safe = filter->checkFace(nav_mesh, type, false, nullptr);
    } else {
        const f32 value = ksys::phys::getNavMeshFaceValueMaybe(character_type, type);
        safe = !(sead::Mathf::abs(value) > std::numeric_limits<f32>::max());
    }

    if (safe) {
        mResult = *face;
        return true;
    }
    return false;
}

}  // namespace uking::action
