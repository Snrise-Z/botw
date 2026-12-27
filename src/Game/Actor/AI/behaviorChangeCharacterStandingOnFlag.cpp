#include "Game/Actor/AI/behaviorChangeCharacterStandingOnFlag.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::behavior {

ChangeCharacterStandingOnFlag::ChangeCharacterStandingOnFlag(const InitArg& arg) : Behavior(arg) {}

ChangeCharacterStandingOnFlag::~ChangeCharacterStandingOnFlag() = default;

bool ChangeCharacterStandingOnFlag::init_(sead::Heap* heap) {
    return true;
}

void ChangeCharacterStandingOnFlag::enter() {}

void ChangeCharacterStandingOnFlag::calc() {
    auto* body = mActor->getMainBody();
    if (body && mActor->getScale().x < *mChangeScaleLimit)
        body->setNoCharStandingOn(!*mSetValue);
}

void ChangeCharacterStandingOnFlag::leave() {}

void ChangeCharacterStandingOnFlag::loadParams() {
    getF32(&mChangeScaleLimit, "ChangeScaleLimit");
    getBool(&mSetValue, "SetValue");
}

}  // namespace uking::behavior
