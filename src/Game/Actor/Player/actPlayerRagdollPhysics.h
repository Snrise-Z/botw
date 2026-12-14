#pragma once

#include "Game/Actor/Player/actWakeBoardPhysics.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class PlayerClimbPhysics;
class PlayerSurfaceProbe;
class ShieldSurfingPhysics;

/// Container for the player's ragdoll and board physics.
///
/// Only the parts needed by already decompiled code are modelled; the remainder of the layout
/// has not been decompiled yet.
class PlayerRagdollPhysics {
public:
    virtual ~PlayerRagdollPhysics();

    /* 0x08 */ u8 _8[0xb0 - 0x8];
    /* 0xb0 */ PlayerClimbPhysics* mClimbPhysics = nullptr;
    /* 0xb8 */ ShieldSurfingPhysics* mShieldSurfingPhysics = nullptr;
    /* 0xc0 */ WakeBoardPhysics* mWakeBoardPhysics = nullptr;
    /* 0xc8 */ PlayerSurfaceProbe* mSurfaceProbe = nullptr;
    /* 0xd0 */ u8 _d0[0x2b8 - 0xd0];
};
KSYS_CHECK_SIZE_NX150(PlayerRagdollPhysics, 0x2b8);

}  // namespace uking::act
