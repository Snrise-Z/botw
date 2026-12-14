#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace ksys::act {

CCAccessor::~CCAccessor() = default;

CCAccessor::CCAccessor() = default;

phys::CharacterController* CCAccessor::getCharacterController(Actor* actor) {
    if (!actor)
        return nullptr;
    return actor->getCharacterController();
}

void CCAccessor::resetRigidBodyMotion(Actor* actor) {
    if (auto* physics = actor->getPhysics())
        physics->resetRigidBodyMotion();
}

}  // namespace ksys::act
