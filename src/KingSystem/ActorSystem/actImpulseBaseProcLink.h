#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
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
    /* 0x10 */ phys::RigidBody* mRigidBody = nullptr;
    /// The part of the impulse that exceeded the rigid body's maximum impulse, or zero.
    /* 0x18 */ f32 mExceededImpulse = 0.0f;
    /// The impulse that the actor received.
    /* 0x1c */ f32 mImpulse = 0.0f;
    /// Relative velocity direction, or the source velocity direction for bullets. May be zero.
    /* 0x20 */ sead::Vector3f mDirection = sead::Vector3f::ez;
    /* 0x2c */ sead::Matrix34f mSourceMtx = sead::Matrix34f::ident;
    /// Midpoint of the two rigid bodies.
    /* 0x5c */ sead::Vector3f mHitPosition = sead::Vector3f::zero;
};

}  // namespace ksys::act
