#pragma once

#include <math/seadVector.h>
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
    // TODO: model/name the rest of the layout.
    u8 _0[0x70];  // 0x000

public:
    /// Gravity that is applied to the controller. Copied from ksys::phys::System.
    /* 0x70 */ sead::Vector3f mGravity;

private:
    u8 _7c[0x98];             // 0x07c
    sead::BitFlag16 mFlags0;  // 0x114
    sead::BitFlag16 mFlags1;  // 0x116
};

}  // namespace ksys::phys
