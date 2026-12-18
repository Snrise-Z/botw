#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

class hkpBreakableConstraintData;
class hkpConstraintData;
class hkpConstraintInstance;
class hkpRigidBody;

namespace sead {
class Heap;
}  // namespace sead

namespace ksys::phys {

class BreakableConstraintData;
class RigidBody;
class StaticCompoundRigidBodyGroup;

/// Identifies the kind of a constraint. Every constraint class passes its own value to the
/// Constraint constructor, which stores it in the object.
enum class ConstraintType : u32 {
    FixedCs = 0,
    BAndSCs = 1,
    BAndSLimitAngYCs = 2,
    HingeCs = 3,
    LimitHingeCs = 4,
    SliderCs = 5,
    PulleyCs = 6,
    CogWheelCs = 7,
    RackAndPinionCs = 8,
    MotorcycleType1Cs = 9,
};

/// The parameters that the Param struct of every constraint class starts with.
struct ConstraintParam {
    /// The body that the constraint connects; the physics system's dummy body is used instead
    /// when this is null.
    RigidBody* mBodyA = nullptr;  // 0x00
    /// The second body that the constraint connects; used when no static compound body group
    /// is given.
    RigidBody* mBodyB = nullptr;  // 0x08
    /// The static compound body group that the second body is resolved from.
    StaticCompoundRigidBodyGroup* mBodyGroup = nullptr;  // 0x10
    /// Whether Havok solves the constraint in the time-of-impact phase (PRIORITY_TOI) instead
    /// of the normal phase (PRIORITY_PSI).
    bool mUseToiPriority = true;  // 0x18
    /// Whether the constraint breaks when the impulse applied to it exceeds mBreachImpulse.
    bool mBreakable = false;   // 0x19
    u8 _1a[0x1c - 0x1a] = {};  // 0x1a
    /// The impulse at which the constraint breaks; only used when mBreakable is set.
    f32 mBreachImpulse = 10.0f;  // 0x1c
    /// Not used by any of the constraint types that have been decompiled yet.
    bool _20 = true;           // 0x20
    u8 _21[0x24 - 0x21] = {};  // 0x21
};
// The derived Param structs reuse the trailing padding of the base, so its fields keep their
// original offsets.
KSYS_CHECK_SIZE_NX150(ConstraintParam, 0x28);

/// Wraps a constraint's Havok data in breakable constraint data so that the constraint breaks
/// when the impulse applied to it exceeds a threshold.
class BreakableConstraintData {
public:
    virtual ~BreakableConstraintData() = default;

    /// The breakable Havok constraint data that wraps the constraint's own data.
    hkpBreakableConstraintData* mData = nullptr;  // 0x08
    /// The Havok constraint instance that was created from the breakable data.
    hkpConstraintInstance* mInstance = nullptr;  // 0x10
};
KSYS_CHECK_SIZE_NX150(BreakableConstraintData, 0x18);

class Constraint {
    SEAD_RTTI_BASE(Constraint)

public:
    Constraint(hkpConstraintInstance* instance, RigidBody* body_a, RigidBody* body_b,
               const ConstraintType& type, BreakableConstraintData* breakable);
    virtual ~Constraint();

    /// No-op if instance is null.
    static void destroy(Constraint* instance);

    /// Return true if at least one rigid body is attached to this constraint.
    bool hasBody() const;
    /// Detach the rigid body at the given index (0 or 1) and reset its state.
    void detachBody(int body_idx);
    /// Disable the constraint and request the corresponding physics update.
    void disable();

    RigidBody* getBody(int body_idx) const { return mBodies[body_idx]; }

    /// Returns the body at @a body_idx, falling back to the pending body list when the active
    /// list entry is empty (0x7100f6abd8).
    RigidBody* getBodyOrPending(int body_idx) const;

    /// Attaches @a body as the constraint's second body and queues the physics update
    /// (0x7100f6a92c).
    void attachBody(RigidBody* body);

    /// Attaches a rigid body resolved from @a group as the constraint's second body and queues
    /// the physics update (0x7100f6a9d4).
    void attachStaticCompoundBody(StaticCompoundRigidBodyGroup* group);

    /// Requests that the constraint be activated in the physics world (0x7100f69ff0).
    void enable();

    /// Creates the listener of the constraint's Havok constraint instance and attaches it to
    /// that instance (0x7100f6a180).
    void addInstanceListener(sead::Heap* heap);

    /// Whether the constraint is enabled (bit 0 of the state flags).
    bool isEnabled() const { return mFlags & 1; }

private:
    u8 _08[0x28];
    /// Bodies that have not been added to the physics world yet (fallback for getBodyOrPending).
    RigidBody* mPendingBodies[2];  // 0x30, 0x38
    RigidBody* mBodies[2];         // 0x40, 0x48

public:
    /// Constraint state flags; bit 0 marks the constraint as no longer needing an update.
    /* 0x50 */ u8 mFlags = 0;
};

/// Returns @a param's first body, or the physics system's dummy body if the parameter has none
/// (0x7100f69f88).
RigidBody* getBodyA(const ConstraintParam& param);

/// Returns @a param's second body, resolved from the static compound body group when the
/// parameter has one (0x7100f69fac).
RigidBody* getBodyB(const ConstraintParam& param);

/// Returns the Havok body of the physics system's dummy body, which is used as the first entity
/// of constraints that only have one real body (0x7100f69fd8).
hkpRigidBody* getDummyHkBody();

/// Wraps @a data in breakable constraint data if @a param asks for a breakable constraint, or
/// returns null otherwise (0x7100f6aca8).
BreakableConstraintData* createBreakableConstraintData(hkpConstraintData* data,
                                                       const ConstraintParam& param,
                                                       sead::Heap* heap);

}  // namespace ksys::phys
