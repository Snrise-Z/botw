#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/CharacterRigidBody/hkpCharacterRigidBody.h>
#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

class hkpCharacterRigidBodyCinfo;

namespace ksys::phys {

class CharacterRigidBody : public hkpCharacterRigidBody {
public:
    explicit CharacterRigidBody(const hkpCharacterRigidBodyCinfo& cinfo);
    ~CharacterRigidBody() override;

private:
    f32 mScale;     // 0x88
    f32 mMaxForce;  // 0x8c
};
KSYS_CHECK_SIZE_NX150(CharacterRigidBody, 0x90);

}  // namespace ksys::phys
