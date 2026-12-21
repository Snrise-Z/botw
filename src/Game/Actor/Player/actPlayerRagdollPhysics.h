#pragma once

#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking::act {

class PlayerClimbPhysics;
class PlayerSurfaceProbe;
class ShieldSurfingPhysics;
class WakeBoardPhysics;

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
    /* 0xd0 */ u8 _d0[0x110 - 0xd0];
    /// Ragdoll flags; bit 6 is set while the player is ragdolling and is checked by
    /// PlayerBase::isRagdollActiveMaybe.
    /* 0x110 */ u8 mRagdollFlags;
    /// More ragdoll flags; bit 1 is also checked by PlayerBase::isRagdollActiveMaybe.
    /* 0x111 */ u8 mRagdollFlags2;
    /* 0x112 */ u8 _112[0x2b8 - 0x112];
};
KSYS_CHECK_SIZE_NX150(PlayerRagdollPhysics, 0x2b8);

/// Stops the player's ragdoll: its rigid bodies are removed from the world and its flags are
/// cleared so that the character controller can move the player again.
/// The body (0x7100eb51e0) has not been decompiled yet; only its signature is known.
void stopPlayerRagdoll(PlayerRagdollPhysics* ragdoll);

/// Starts a rolling ragdoll: the ragdoll is flagged as rolling and handed to
/// startPlayerRagdoll() together with @a velocity and @a angular_velocity, which seed its
/// linear and angular motion, and @a force, which is passed through to startPlayerRagdoll().
/// The body (0x7100eb51b0) has not been decompiled yet; only its signature is known.
void startPlayerRollingRagdoll(PlayerRagdollPhysics* ragdoll, const sead::Vector3f& velocity,
                               const sead::Vector3f& angular_velocity, bool force);

/// Tells the ragdoll where the player should land when they get off a horse. When @a enabled is
/// set the position is stored and the ragdoll is flagged to use it, otherwise the position is
/// cleared.
void setPlayerRagdollHorseGetOffPosMaybe(PlayerRagdollPhysics* ragdoll, bool enabled,
                                         const sead::Vector3f& pos);

}  // namespace uking::act
