#include "KingSystem/Physics/Constraint/physConstraint.h"

namespace ksys::phys {

void Constraint::destroy(Constraint* instance) {
    delete instance;
}

bool Constraint::hasBody() const {
    return mBodies[0] != nullptr || mBodies[1] != nullptr;
}

// NON_MATCHING: the instruction that scales the body index by the pointer size is scheduled before
// the pending-body array base address instead of after it; the logic is identical.
RigidBody* Constraint::getBodyOrPending(int body_idx) const {
    const int idx = u32(body_idx) < 2 ? body_idx : 0;
    RigidBody* const* bodies = mBodies[idx] == nullptr ? mPendingBodies : mBodies;
    return bodies[idx];
}

}  // namespace ksys::phys
