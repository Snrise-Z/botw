#include "Game/Actor/AI/aiNavMeshFaceQueryFilter.h"
#include <math/seadMathCalcCommon.h>
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

// NON_MATCHING: The compiler prepares false on the rejection paths separately and returns the
// area comparison directly instead of branching to shared boolean return blocks.
bool NavMeshFaceQueryFilter::invoke(void* face) {
    const s32 type = ksys::phys::getNavMeshFaceType(face);
    if (type == 6 || type == 8)
        return false;

    auto* character = mCharacter;
    if (character->mFaceFilter) {
        if (!character->mFaceFilter->checkFace(character, type, false, nullptr))
            return false;
    } else {
        const f32 value = ksys::phys::getNavMeshFaceValueMaybe(character->mCharacterType, type);
        if (sead::Mathf::abs(value) > sead::Mathf::maxNumber())
            return false;
    }

    // The caller can still use the last traversable face if all of them were too small.
    const auto* result = static_cast<const ksys::phys::NavMeshQueryResult*>(face);
    mFace = *result;
    return ksys::phys::getNavMeshFaceArea(result, nullptr) >= mMinArea;
}

}  // namespace uking::ai
