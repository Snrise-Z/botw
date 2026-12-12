#pragma once
#include "KingSystem/Physics/physDefines.h"

namespace ksys::phys {

class RigidBody;

class CharacterController {
public:
    void sub_7100F5EC30();
    void sub_7100F60604();
    void disableContactLayer(ContactLayer);

    RigidBody* getRigidBody() const;
};

}  // namespace ksys::phys
