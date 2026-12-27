#include "Game/Actor/AI/behaviorSetCollisionImpulseScale.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::behavior {

SetCollisionImpulseScale::SetCollisionImpulseScale(const InitArg& arg) : Behavior(arg) {}

SetCollisionImpulseScale::~SetCollisionImpulseScale() = default;

bool SetCollisionImpulseScale::init_(sead::Heap* heap) {
    return true;
}

void SetCollisionImpulseScale::enter() {
    if (auto* controller = mActor->getCharacterController()) {
        mSavedScale = controller->getColImpulseScale();
        controller->setColImpulseScale(*mScale);
    }
}

void SetCollisionImpulseScale::calc() {}

void SetCollisionImpulseScale::leave() {
    if (auto* controller = mActor->getCharacterController())
        controller->setColImpulseScale(mSavedScale);
}

void SetCollisionImpulseScale::loadParams() {
    getF32(&mScale, "Scale");
}

}  // namespace uking::behavior
