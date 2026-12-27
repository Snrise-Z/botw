#pragma once

#include "KingSystem/Physics/NavMesh/physNavMeshAreaSearchQuery.h"

namespace uking::act {

/// Looks for space to call a horse and tracks whether the traversal reaches the target face.
class HorseCallNavMeshQuery : public ksys::phys::NavMeshAreaSearchQuery {
public:
    enum class TargetFaceState : u8 {
        Invalid,
        Valid,
        Visited,
    };

    void execute(ksys::phys::HavokAI* havok_ai) override;
    bool invoke(ksys::phys::NavMeshQueryResult* face, const hkVector4f& start) override;

    sead::Vector3f mTargetPos = sead::Vector3f::zero;
    /// Borrows the result on the stack of execute() during the traversal only.
    const ksys::phys::NavMeshQueryResult* mTargetFace{};
    TargetFaceState mTargetFaceState = TargetFaceState::Invalid;
};
KSYS_CHECK_SIZE_NX150(HorseCallNavMeshQuery, 0x68);

}  // namespace uking::act
