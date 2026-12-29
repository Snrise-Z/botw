#include "Game/Actor/AI/behaviorForceFixed.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::behavior {

static constexpr u32 ControllerFixed = 1 << 2;
static constexpr u32 FixedAgainstCharacters = 1 << 10;
static constexpr u32 FixedAgainstOtherBodies = 1 << 11;

ForceFixed::ForceFixed(const InitArg& arg) : Behavior(arg) {}

bool ForceFixed::init_(sead::Heap*) {
    return true;
}

void ForceFixed::enter() {
    if (auto* cc = mActor->getCharacterController()) {
        mWasFixedAgainstCharacters = cc->mFlags2.isOn(FixedAgainstCharacters);
        mWasFixedAgainstOtherBodies = cc->mFlags2.isOn(FixedAgainstOtherBodies);
        mWasControllerFixed = cc->mFlags2.isOn(ControllerFixed);
        cc->mFlags2.set(FixedAgainstCharacters | FixedAgainstOtherBodies);
        cc->setFixed(true);
    } else if (auto* body = mActor->getMainBody()) {
        mWasMainBodyFixed = body->hasFlag(ksys::phys::RigidBody::Flag::Fixed);
        body->setFixed(ksys::phys::Fixed{true}, ksys::phys::PreserveVelocities{false});
    }
}

void ForceFixed::calc() {
    if (auto* cc = mActor->getCharacterController()) {
        if (cc->mFlags2.isOff(FixedAgainstCharacters))
            cc->mFlags2.set(FixedAgainstCharacters);
        if (cc->mFlags2.isOff(FixedAgainstOtherBodies))
            cc->mFlags2.set(FixedAgainstOtherBodies);
        if (cc->mFlags2.isOff(ControllerFixed))
            cc->setFixed(true);
    } else if (auto* body = mActor->getMainBody()) {
        if (!body->hasFlag(ksys::phys::RigidBody::Flag::Fixed))
            body->setFixed(ksys::phys::Fixed{true}, ksys::phys::PreserveVelocities{false});
    }
}

void ForceFixed::leave() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->mFlags2.change(FixedAgainstCharacters, mWasFixedAgainstCharacters);
        cc->mFlags2.change(FixedAgainstOtherBodies, mWasFixedAgainstOtherBodies);
        cc->setFixed(mWasControllerFixed);
    } else if (auto* body = mActor->getMainBody()) {
        body->setFixed(ksys::phys::Fixed{mWasMainBodyFixed}, ksys::phys::PreserveVelocities{true});
    }
}

void ForceFixed::loadParams() {}

}  // namespace uking::behavior
