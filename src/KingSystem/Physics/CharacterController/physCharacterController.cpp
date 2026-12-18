#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace ksys::phys {

void CharacterController::setGravityFactor(f32 gravity_factor) {
    mFlags0.setBit(5);
    mGravityFactor = gravity_factor;
}

void CharacterController::setJumping(bool enabled) {
    mFlags2.changeBit(0, enabled);
    mFlags0.setBit(5);
}

void CharacterController::setJumpHeight(f32 height) {
    mJumpHeight = height;
}

}  // namespace ksys::phys
