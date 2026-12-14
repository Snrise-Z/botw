#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace ksys {
namespace act {
class Actor;
}
namespace as {
class ASList;
}
namespace phys {
class RigidBody;
}  // namespace phys
}  // namespace ksys

namespace uking::act {

/// Physics of the sand seal board ("wake board") the player rides.
///
/// Only the parts needed by already decompiled code are modelled; the remainder of the layout
/// has not been decompiled yet.
class WakeBoardPhysics {
public:
    virtual ~WakeBoardPhysics();

    /// Starts tracking the board and enables boarding physics.
    void start();
    /// Updates the board physics and the boarding animation.
    void calc(ksys::as::ASList* as_list, bool update_boarding_as);

    /* 0x08 */ ksys::act::Actor* mRider = nullptr;
    /* 0x10 */ ksys::phys::RigidBody* mBody = nullptr;
    /* 0x18 */ u8 _18[0x30 - 0x18];
    /// The rigid body the rider's connect rope is attached to.
    /* 0x30 */ ksys::phys::RigidBody* mConnectRopeBody = nullptr;
    /* 0x38 */ u8 _38[0x60 - 0x38];
    /// Board state flags; bit 0 is set once the board is active.
    /* 0x60 */ u16 mFlags = 0;
    /* 0x62 */ u8 _62[0x90 - 0x62];
};
KSYS_CHECK_SIZE_NX150(WakeBoardPhysics, 0x90);

}  // namespace uking::act
