#include "Game/Actor/Horse/actHorseCallNavMeshQuery.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshQueryResult.h"

namespace uking::act {

void HorseCallNavMeshQuery::execute(ksys::phys::HavokAI* havok_ai) {
    const f32 distance = mSearchDistance <= 0.0f ? 2.0f : mSearchDistance;
    sead::Vector3f pos;
    const auto face = havok_ai->queryNavMeshLineOfSight(&pos, mTargetPos, distance);
    mTargetFaceState = face.isValid() ? TargetFaceState::Valid : TargetFaceState::Invalid;
    mTargetFace = &face;
    NavMeshQueryRequestPath::execute(havok_ai);
    mTargetFace = nullptr;
}

bool HorseCallNavMeshQuery::invoke(ksys::phys::NavMeshQueryResult* face, const hkVector4f& start) {
    if (*face == *mTargetFace)
        mTargetFaceState = TargetFaceState::Visited;
    return NavMeshAreaSearchQuery::invoke(face, start);
}

}  // namespace uking::act
