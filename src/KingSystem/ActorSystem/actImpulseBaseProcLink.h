#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::phys {
class RigidBody;
}

namespace ksys::act {

/// Data recorded for an actor that was hit by an impulse (e.g. a stasis launch or a knockback).
/// Only the fields read by decompiled code are modelled; the rest is not known yet.
class ImpulseBaseProcLink {
public:
    /* 0x00 */ BaseProcLink mLink;
    /// The rigid body the impulse was applied to.
    /* 0x10 */ phys::RigidBody* mRigidBody;
    /// The part of the impulse that exceeded the rigid body's maximum impulse, or zero.
    /* 0x18 */ f32 mExceededImpulse;
    /// The impulse that the actor received.
    /* 0x1c */ f32 mImpulse;
};

}  // namespace ksys::act
