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

/// A ball-and-socket constraint: two rigid bodies joined at a pair of pivot points.
class BAndSCs : public Constraint {
    SEAD_RTTI_OVERRIDE(BAndSCs, Constraint)
public:
    /// Parameters used to create a ball-and-socket constraint.
    struct Param {
        RigidBody* mBodyA = nullptr;  // 0x00
        RigidBody* mBodyB = nullptr;  // 0x08
        u8 _10[8] = {};               // 0x10
        /// Whether the constraint is solved with the higher priority. The lower priority is
        /// used when this is false.
        bool mHighPriority = true;  // 0x18
        bool _19 = false;           // 0x19
        /// Impulse at which the constraint is allowed to break.
        f32 mBreakImpulse = 10.0f;                      // 0x1c
        bool _20 = true;                                // 0x20
        sead::Vector3f mPivotA = sead::Vector3f::zero;  // 0x24
        sead::Vector3f mPivotB = sead::Vector3f::zero;  // 0x30
    };

    static BAndSCs* make(const Param& param, sead::Heap* heap);

    /// Sets the two pivot points in the local space of the constraint's bodies,
    /// converting them into a full transform pair (0x7100f6b144).
    void setPivot(const sead::Vector3f& pivot_a, const sead::Vector3f& pivot_b);
};

}  // namespace ksys::phys
