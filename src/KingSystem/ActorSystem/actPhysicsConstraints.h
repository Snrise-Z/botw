#pragma once

#include <container/seadBuffer.h>
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class Constraint;
}

namespace ksys::act {

class Actor;

class PhysicsConstraints {
public:
    PhysicsConstraints();
    ~PhysicsConstraints();

    bool initialize(Actor* actor, sead::Heap* heap);
    void finalize();
    void calc();

    /// Returns whether the actor has any physics constraints.
    bool hasConstraints() const { return mConstraints.size() > 0; }

    /// Enables the actor's physics constraints.
    /// The body (0x7100d40338) has not been decompiled yet; only its signature is known.
    bool enable();

    /// Disables all of the actor's constraints.
    void disable() {
        for (s32 i = 0; i < mConstraints.size(); ++i) {
            auto* cs = mConstraints[i];
            if (cs)
                cs->disable();
        }
    }

private:
    sead::Buffer<phys::Constraint*> mConstraints;
    /// Whether the constraint buffer has been allocated by initialize().
    bool mInitialized = false;
    /// Set once calc() has processed every constraint.
    bool mAllConstraintsSettled = false;
};
KSYS_CHECK_SIZE_NX150(PhysicsConstraints, 0x18);

}  // namespace ksys::act
