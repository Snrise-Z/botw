#pragma once
#include "KingSystem/Physics/physDefines.h"

namespace ksys::phys {

class RigidBody;
class ContactPointInfo;

class CharacterController {
public:
    void sub_7100F5EC30();
    void sub_7100F60604();
    void enableContactLayer(ContactLayer);
    void disableContactLayer(ContactLayer);

    RigidBody* getRigidBody() const;
    ContactPointInfo* getContactPointInfo() const;
};

}  // namespace ksys::phys
