#pragma once

#include <prim/seadBitFlag.h>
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

    /// Whether the character controller allows climbing on water surfaces.
    bool isWaterClimbEnabled() const { return mFlags1.isOnBit(2); }

private:
    // TODO: name the rest of the members.
    u8 _0[0x114];             // 0x000
    sead::BitFlag16 mFlags0;  // 0x114
    sead::BitFlag16 mFlags1;  // 0x116
};

}  // namespace ksys::phys
