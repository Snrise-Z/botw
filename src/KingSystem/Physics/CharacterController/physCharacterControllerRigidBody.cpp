#include "KingSystem/Physics/CharacterController/physCharacterControllerRigidBody.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace ksys::phys {

CharacterControllerRigidBody::CharacterControllerRigidBody(CharacterController* controller,
                                                           hkpRigidBody* hk_body, sead::Heap* heap,
                                                           const sead::SafeString& name)
    : RigidBody(Type::CharacterController, ContactLayerType::Entity, hk_body, name, heap, true),
      mController(controller) {
    setNoCharStandingOn(true);
}

}  // namespace ksys::phys
