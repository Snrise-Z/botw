#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace ksys::phys {

void CharacterController::setGravityFactor(f32 gravity_factor) {
    mFlags0.setBit(5);
    mGravityFactor = gravity_factor;
}

void CharacterController::setGravityEnabled(bool enabled) {
    mFlags2.changeBit(0, enabled);
    mFlags0.setBit(5);
}

}  // namespace ksys::phys
