#include "Game/Actor/AI/behaviorSetMotionType.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::behavior {

SetMotionType::SetMotionType(const InitArg& arg) : Behavior(arg) {}

SetMotionType::~SetMotionType() = default;

bool SetMotionType::init_(sead::Heap* heap) {
    return true;
}

void SetMotionType::enter() {
    if (auto* body = mActor->getMainBody())
        body->changeMotionType(ksys::phys::MotionType::Fixed);
}

void SetMotionType::calc() {}

void SetMotionType::leave() {}

void SetMotionType::loadParams() {}

}  // namespace uking::behavior
