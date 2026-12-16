#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
namespace act {
class Actor;
class RopeBase;
}  // namespace act
namespace as {
class ASList;
}  // namespace as
namespace phys {
class CharacterController;
class CollisionInfo;
class ContactPointInfo;
class InstanceSet;
class RigidBody;
}  // namespace phys
}  // namespace ksys

namespace uking::act {

/// Physics of the sand seal board ("wake board") the player rides.
class WakeBoardPhysics {
public:
    virtual ~WakeBoardPhysics();

    SEAD_RTTI_BASE(WakeBoardPhysics)

    static WakeBoardPhysics* make(ksys::phys::InstanceSet* instance, sead::Heap* heap);
    static void free(WakeBoardPhysics* physics);

    /// Starts tracking the board and enables boarding physics.
    void start();
    /// Updates the board physics and the boarding animation.
    void calc(ksys::as::ASList* as_list, bool update_boarding_as);
    /// Disables boarding physics and detaches the board from the world.
    void stop();

    /// Zeroes the horizontal component of the board's linear velocity.
    void clearHorizontalVelocity();

    /// Writes the board's ground contact state (from the previous frame) to @a grounded and
    /// refreshes the board's contact flags.
    void updateGroundContact(bool* grounded);
    /// Computes the angular velocity that rotates the board upright.
    void calcUprightAngularVelocity(sead::Vector3f* out);
    /// Starts or stops the boarding animation on @a as_list depending on @a grounded.
    void updateBoardingAS(ksys::as::ASList* as_list, bool* grounded);

    /* 0x08 */ ksys::act::Actor* mRider = nullptr;
    /* 0x10 */ ksys::phys::RigidBody* mBody = nullptr;
    /* 0x18 */ ksys::phys::CharacterController* mCharacterController = nullptr;
    /* 0x20 */ ksys::phys::ContactPointInfo* mContactPointInfo = nullptr;
    /* 0x28 */ ksys::phys::CollisionInfo* mCollisionInfo = nullptr;
    /* 0x30 */ ksys::phys::RigidBody* mConnectRopeBody = nullptr;
    /* 0x38 */ ksys::act::Actor* mConnectRopeActor = nullptr;
    /// Board "forward" axis.
    /* 0x40 */ sead::Vector3f mForward = sead::Vector3f::ez;
    /* 0x4c */ sead::Vector3f mInertiaLocal = sead::Vector3f::zero;
    /* 0x58 */ f32 mLinearDamping = 0.0f;
    /// Boarding animation state (stopped/running/airborne).
    /* 0x5c */ s32 mBoardingASState = -1;
    /// Board state flags; bit 0 is set once the board is active.
    /* 0x60 */ u16 mFlags = 0;
    /* 0x64 */ f32 mAngularDamping = 0.0f;
    /* 0x68 */ f32 mMaxAngularVelocity = 0.0f;
    /// Bookkeeping for the rope that connects the board to the sand seal. None of the
    /// decompiled methods read these yet, so they are named after the rope attachment they
    /// track: the factory zero-initialises the state fields and leaves the index unset.
    /* 0x70 */ u64 mRopeBodyHandle = 0;
    /* 0x78 */ u64 mRopeActorHandle = 0;
    /* 0x80 */ u32 mRopeSegmentCount = 0;
    /* 0x84 */ u32 mRopeSegmentIndex;
    /// Time the board has been boarding; used to ramp up the rope bodies' mass.
    /* 0x88 */ f32 mBoardingTime = 0.0f;
};
KSYS_CHECK_SIZE_NX150(WakeBoardPhysics, 0x90);

}  // namespace uking::act
