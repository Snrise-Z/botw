#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace ksys::phys {

// Bit of NavMeshCharacter::mFlags that requests a position update.
static constexpr u32 cFlagApplyPosition = 1 << 2;

void NavMeshCharacter::setPosition(const sead::Vector3f& pos) {
    if (pos.isNan())
        return;

    mCS.lock();
    mPosition = pos;
    mFlags.fetchOr(cFlagApplyPosition);
    mCS.unlock();
}

void NavMeshCharacter::setSearchDirection(const sead::Vector3f& dir) {
    if (dir.isNan())
        return;

    // Only the horizontal components are used for the search direction.
    sead::Vector3f normalized(dir.x, 0.0f, dir.z);
    if (normalized.normalize() != 0.0f) {
        mCurrentDir = normalized;
        mMoveDir = normalized;
    }
}

}  // namespace ksys::phys
