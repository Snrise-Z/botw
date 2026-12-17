#pragma once

#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

class RigidBody;
class StaticCompoundRigidBodyGroup;

/// A fixed constraint that keeps a bone attached to a physics body at a fixed transform.
class FixedCs : public Constraint {
    SEAD_RTTI_OVERRIDE(FixedCs, Constraint)
public:
    /// Parameters used to create a fixed constraint.
    struct Param {
        /// The body the constraint is attached to.
        RigidBody* mBodyA = nullptr;  // 0x00
        /// Fallback body; used when no static compound body group is given.
        RigidBody* mBodyB = nullptr;  // 0x08
        /// Static compound rigid body group; takes precedence over mBodyB.
        StaticCompoundRigidBodyGroup* mBodyGroup = nullptr;  // 0x10
        /// Whether the constraint gets priority 3 instead of 1.
        bool _18 = true;  // 0x18
        /// Whether the constraint can break.
        bool _19 = false;  // 0x19
        /// Impulse at which the constraint breaks, used when _19 is set.
        f32 _1c = 10.0f;                                 // 0x1c
        bool _20 = true;                                 // 0x20
        sead::Matrix34f mMtxA = sead::Matrix34f::ident;  // 0x24
        sead::Matrix34f mMtxB = sead::Matrix34f::ident;  // 0x54
    };

    static FixedCs* make(const Param& param, sead::Heap* heap);
    static FixedCs* make(sead::Heap* heap);

    /// Sets the body-space transforms of the two attached bodies.
    void setBodyTransforms(const sead::Matrix34f& mtx_a, const sead::Matrix34f& mtx_b);
};

}  // namespace ksys::phys
