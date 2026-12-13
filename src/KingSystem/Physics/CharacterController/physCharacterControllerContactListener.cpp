#include "KingSystem/Physics/CharacterController/physCharacterControllerContactListener.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace ksys::phys {

// NON_MATCHING: the original materialises the zero vectors through several distinct
// constant-pool entries, whereas clang reuses a single one here.
CharacterControllerContactListener::CharacterControllerContactListener(
    CharacterController* controller)
    : mController(controller) {}

CharacterControllerContactListener::~CharacterControllerContactListener() = default;

}  // namespace ksys::phys
