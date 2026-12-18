#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace ksys::chm {
class Object;
class World;
}  // namespace ksys::chm

namespace ksys::act {

/// Runtime "chemical" (element) data attached to an actor. Only the fields needed so far are
/// named; the rest is padding.
class Chemical {
public:
    /// Returns the chemical object with the given index, or null if there is no such object.
    chm::Object* getStuff(s32 index);
    /// Returns the chemical object with the given name, or null if there is no such object.
    /// The body (0x7100e381dc) has not been decompiled yet; only its signature is known.
    chm::Object* getStuff(const sead::SafeString& name);

    /// Starts the ignition of the chemical object: the element is marked as igniting and its
    /// timers and counter are reset, so the chemical simulation burns it on its next update.
    /// The body (0x7100d909a4) has not been decompiled yet; only its signature is known.
    void ignite();

    /// Turns the element on with the given state; the remaining arguments configure the change.
    void setElementState(s32 state, s32 a1, bool a2, bool a3, bool a4);
    /// Turns the element off again.
    void resetElementState();

    /// Sets the remaining chemical energy back to zero.
    void resetEnergy();

    /// Restores the chemical's default state and releases its sub-objects.
    void reset();

    /// Enables or disables the chemical; a disabled chemical is not applied to other actors.
    void setDisabled(bool disabled);

    /// Drains the chemical's energy according to the requested discharge and returns the
    /// resulting energy density. The energy stops at zero; the drain rate is scaled by how
    /// far the current density is below the required voltage.
    f32 updateEnergyDensity(f32 elec_req, f32 vol_req, f32 delta_frame);

    u8 _0[0xc];  // 0x0
    u32 mFlags;  // 0xc

    u8 _10[0x58 - 0x10];  // 0x10
    /// Volume of the chemical object; the electric switch actions use it to turn the object's
    /// energy into the volume-based rates they work with.
    f32 mVolume;          // 0x58
    u8 _5c[0x60 - 0x5c];  // 0x5c
    /// The chemical world the object belongs to.
    chm::World* mWorld;   // 0x60
    u32 mElementType;     // 0x68
    u8 _6c[0xb8 - 0x6c];  // 0x6c
    /// Chemical status flags. Bit 4 (0x10) is set while an element status effect is active;
    /// read by hasActiveChemicalStatusEffect and uking::ai::ExplodeCheck.
    u8 mStatusFlags;      // 0xb8
    u8 _b9[0xbc - 0xb9];  // 0xb9
    /// Bit 13 is set while the actor is affected by wind; read by uking::ai::SwitchWindHit.
    u16 mStateFlags;  // 0xbc
    /// Per-element behaviour flags; bit 5 is set while the chemical is disabled.
    u8 mElementFlags;  // 0xbe
    u8 _bf;            // 0xbf
    u8 mElementState;  // 0xc0
    // Not touched by any other decompiled function yet; reset by the WillBall AI when it enters.
    u8 _c1[0xe4 - 0xc1];  // 0xc1
    /// Velocity of the wind that is currently acting on the chemical object.
    sead::Vector3f mWindVelocity;  // 0xe4
    u8 _f0[0x14c - 0xf0];          // 0xf0
    f32 mLightningStrikeTimer;     // 0x14c
    u8 _150[0x170 - 0x150];        // 0x150
    /// Gauge value that the UI player's environment gauge is set to.
    u32 mUiPlayerEnvGaugeValue;  // 0x170
    u8 _174[0x1b4 - 0x174];      // 0x174
    /// Remaining energy of the chemical; drained by the electric switch AI actions.
    f32 mEnergy;  // 0x1b4
    /// Energy density (energy / volume); zero once the energy has been drained completely.
    f32 mEnergyDensity;  // 0x1b8
};

}  // namespace ksys::act
