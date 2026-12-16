#include "Game/Actor/Player/actPlayer.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::act {

Player::RideInfo::RideInfo(ksys::act::Actor* owner) : FootRotationRideInfo(owner) {}

Player::RideInfo::~RideInfo() {
    if (mFixedCs) {
        ksys::phys::Constraint::destroy(mFixedCs);
        mFixedCs = nullptr;
    }
}

void Player::RideInfo::destroyFixedCs() {
    if (mFixedCs) {
        ksys::phys::Constraint::destroy(mFixedCs);
        mFixedCs = nullptr;
    }
}

void Player::RideInfo::stopRotation() {
    FootRotationRideInfo::stopRotation();

    mRidingBody = mOwner->findPhysicsBodyByName("Player", "Riding");
    if (mRidingBody && mFixedCs)
        mRidingBody->setGravityFactor(0.0f);

    mFlags.makeAllZero();
}

}  // namespace uking::act
