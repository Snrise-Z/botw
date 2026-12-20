#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace ksys::phys {

class RigidBody;
class StaticCompoundRigidBodyGroup;

class Constraint {
    SEAD_RTTI_BASE(Constraint)

public:
    // FIXME: types
    Constraint();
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

    /// Attaches @a body_a and @a body_b as the constraint's first and second body and queues the
    /// physics update. Returns whether both bodies were attached (0x7100f6aaa4).
    bool attachBodies(RigidBody* body_a, RigidBody* body_b);

    /// Attaches a rigid body resolved from @a group as the constraint's second body and queues
    /// the physics update (0x7100f6a9d4).
    void attachStaticCompoundBody(StaticCompoundRigidBodyGroup* group);

    /// Requests that the constraint be activated in the physics world (0x7100f69ff0).
    void enable();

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

}  // namespace ksys::phys
