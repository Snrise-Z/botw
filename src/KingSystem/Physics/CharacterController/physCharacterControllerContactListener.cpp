#include "KingSystem/Physics/CharacterController/physCharacterControllerContactListener.h"

namespace ksys::phys {

CharacterControllerContactListener::CharacterControllerContactListener(
    CharacterController* controller)
    : mController(controller) {}

CharacterControllerContactListener::~CharacterControllerContactListener() = default;

}  // namespace ksys::phys
