#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

class RigidBody;
class StaticCompoundRigidBodyGroup;

/// A ball-and-socket constraint: two rigid bodies joined at a pair of pivot points.
class BAndSCs : public Constraint {
    SEAD_RTTI_OVERRIDE(BAndSCs, Constraint)
public:
    /// Parameters used to create a ball-and-socket constraint.
    struct Param {
        /// The two bodies that are joined.
        RigidBody* mBodyA = nullptr;  // 0x00
        /// Second body; also the fallback body when no static compound body is given.
        RigidBody* mBodyB = nullptr;  // 0x08
        /// Static compound rigid body group, or null to use mBodyB directly.
        StaticCompoundRigidBodyGroup* _10 = nullptr;  // 0x10
        /// Selects the constraint priority (3 when true, 1 when false).
        bool _18 = true;  // 0x18
        /// Whether the constraint can break (shared parameter prefix of FixedCs).
        bool _19 = false;  // 0x19
        /// Impulse at which the constraint breaks, used when _19 is set.
        f32 _1c = 10.0f;  // 0x1c
        bool _20 = true;  // 0x20
        /// Body-space pivot points passed to hkpBallAndSocketConstraintData::setInBodySpace.
        sead::Vector3f mPivotA = sead::Vector3f::zero;  // 0x24
        sead::Vector3f mPivotB = sead::Vector3f::zero;  // 0x30
    };

    static BAndSCs* make(const Param& param, sead::Heap* heap);

    /// Sets the two pivot points in the local space of the constraint's bodies,
    /// converting them into a full transform pair (0x7100f6b144).
    void setPivot(const sead::Vector3f& pivot_a, const sead::Vector3f& pivot_b);
};

}  // namespace ksys::phys
