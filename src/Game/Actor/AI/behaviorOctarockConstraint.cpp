#include "Game/Actor/AI/behaviorOctarockConstraint.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::behavior {

OctarockConstraint::OctarockConstraint(const InitArg& arg) : Behavior(arg) {}

OctarockConstraint::~OctarockConstraint() = default;

void OctarockConstraint::enter() {
    if (auto* cc = mActor->getCharacterController())
        cc->mFlags2.set(0xc00);
}

void OctarockConstraint::leave() {
    if (auto* cc = mActor->getCharacterController())
        cc->mFlags2.reset(0xc00);
}

}  // namespace uking::behavior
