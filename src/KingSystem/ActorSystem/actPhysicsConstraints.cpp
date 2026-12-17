#include "KingSystem/ActorSystem/actPhysicsConstraints.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace ksys::act {

PhysicsConstraints::PhysicsConstraints() = default;

PhysicsConstraints::~PhysicsConstraints() {
    finalize();
}

void PhysicsConstraints::finalize() {
    for (auto*& cs : mConstraints) {
        if (cs) {
            phys::Constraint::destroy(cs);
            cs = nullptr;
        }
    }
    mConstraints.freeBuffer();
    mInitialized = false;
    mAllConstraintsSettled = false;
}

// NON_MATCHING: the zero passed to getBodyOrPending is materialized with a 32-bit move instead of a
// 64-bit move.
void PhysicsConstraints::calc() {
    if (mAllConstraintsSettled)
        return;

    s32 num_processed = 0;
    for (auto* cs : mConstraints) {
        if (!cs)
            return;

        if (!(cs->mFlags & 1)) {
            auto* body_a = cs->getBodyOrPending(0);
            auto* body_b = cs->getBodyOrPending(1);

            if (!body_a || !(body_a->isAddedToWorld() || body_a->isAddingBodyToWorld()))
                continue;
            if (body_b && !body_b->isAddedToWorld() && !body_b->isAddingBodyToWorld())
                continue;

            cs->enable();
        }

        ++num_processed;
    }

    mAllConstraintsSettled = num_processed == mConstraints.size();
}

}  // namespace ksys::act
