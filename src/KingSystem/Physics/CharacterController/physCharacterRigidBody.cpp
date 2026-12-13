#include "KingSystem/Physics/CharacterController/physCharacterRigidBody.h"

namespace ksys::phys {

CharacterRigidBody::CharacterRigidBody(const hkpCharacterRigidBodyCinfo& cinfo)
    : hkpCharacterRigidBody(cinfo) {
    mScale = 1.0f;
    mMaxForce = 10000.0f;
}

CharacterRigidBody::~CharacterRigidBody() = default;

}  // namespace ksys::phys
