#pragma once

#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/Types.h"

class hkpRigidBody;

namespace ksys::phys {

class CharacterController;

class CharacterControllerRigidBody : public RigidBody {
public:
    CharacterControllerRigidBody(CharacterController* controller, hkpRigidBody* hk_body,
                                 sead::Heap* heap, const sead::SafeString& name);

private:
    CharacterController* mController;  // 0xd0
};
KSYS_CHECK_SIZE_NX150(CharacterControllerRigidBody, 0xd8);

}  // namespace ksys::phys
