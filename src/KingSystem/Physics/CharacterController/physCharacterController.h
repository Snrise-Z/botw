#pragma once

#include <math/seadVector.h>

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

private:
    // TODO: model the rest of the layout.
    u8 _0[0x70];

public:
    /// Gravity that is applied to the controller. Copied from ksys::phys::System.
    /* 0x70 */ sead::Vector3f mGravity;
};

}  // namespace ksys::phys
