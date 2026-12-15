#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/actMotorcycleWheelContactListener.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// One of the Master Cycle Zero's wheels. Initialised by initMotorcycleWheel().
struct MotorcycleWheel {
    /* 0x000 */ ksys::phys::RigidBody* mBody{};
    /* 0x008 */ u8 _08[0x140];
    /// The wheel's hinge and suspension constraints.
    /* 0x148 */ ksys::phys::Constraint* mConstraintA{};
    /* 0x150 */ ksys::phys::Constraint* mConstraintB{};
    /// Listener that unregisters the wheel's rigid body from its physics entity on destruction.
    /* 0x158 */ MotorcycleWheelContactListener* mContactListener{};
    /* 0x160 */ u8 _160[0x50];
};
KSYS_CHECK_SIZE_NX150(MotorcycleWheel, 0x1b0);

}  // namespace uking::act
