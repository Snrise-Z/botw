#pragma once

#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Utils/Types.h"

class hkpFixedConstraintData;

namespace sead {
class Heap;
}

namespace ksys::phys {

class RigidBody;
class StaticCompoundRigidBodyGroup;

/// A fixed constraint that keeps two bodies at a fixed transform relative to each other.
class FixedCs : public Constraint {
    SEAD_RTTI_OVERRIDE(FixedCs, Constraint)
public:
    /// Parameters used to create a fixed constraint.
    struct Param {
        /// The two bodies that the constraint attaches.
        RigidBody* mBodyA = nullptr;  // 0x00
        /// Second body; also the fallback body when no static compound body is given.
        RigidBody* mBodyB = nullptr;  // 0x08
        /// Static compound rigid body group, or null to use mBodyB directly.
        StaticCompoundRigidBodyGroup* mBodyGroup = nullptr;  // 0x10
        /// Selects the constraint priority (3 when true, 1 when false).
        bool _18 = true;  // 0x18
        /// Whether the constraint can break.
        bool _19 = false;  // 0x19
        /// Impulse at which the constraint breaks, used when _19 is set.
        f32 _1c = 10.0f;  // 0x1c
        bool _20 = true;  // 0x20
        /// The transforms of the two bodies in body space.
        sead::Matrix34f mMtxA = sead::Matrix34f::ident;  // 0x24
        sead::Matrix34f mMtxB = sead::Matrix34f::ident;  // 0x54
    };

    static FixedCs* make(const Param& param, sead::Heap* heap);
    /// Creates a fixed constraint with no bodies and the default parameters
    /// (0x7100f6d358).
    static FixedCs* make(sead::Heap* heap);

    /// Sets the transforms of the constraint's two bodies and of its attachment frame in world
    /// space (0x7100f6d420).
    void setInWorldSpace(const sead::Matrix34f& mtx_a, const sead::Matrix34f& mtx_b,
                         const sead::Matrix34f& mtx_frame);

    /// Sets the transforms of the constraint's two bodies in body space (0x7100f6d6d8).
    void setInBodySpace(const sead::Matrix34f& mtxA, const sead::Matrix34f& mtxB);

private:
    // The rest of Constraint's layout is not modelled yet, so keep the Havok
    // constraint data pointer at its original offset.
    u8 _58[0x60];                             // 0x58
    hkpFixedConstraintData* mData = nullptr;  // 0xb8
};

KSYS_CHECK_SIZE_NX150(FixedCs, 0xc0);

}  // namespace ksys::phys
