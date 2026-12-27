#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Chemical/chmSystemConfig.h"

namespace ksys::chm {
class Object;
class World;
}  // namespace ksys::chm

namespace ksys::act {

/// Values of Chemical::mElementState, the state of the actor's chemical element. The chemical
/// simulation defines more states than these; only the ones the game code reads are named.
enum class ElementState : u8 {
    /// The element is in its default state; no element is acting on the actor.
    Default = 1,
    /// The element is burning; the chemical simulation spawns the material's burning elements in
    /// this state.
    Burning = 2,
    /// The element has burned itself out.
    BurnedOut = 3,
    /// The element was ignited and is about to explode; the chemical simulation spawns the
    /// material's explosion elements in this state, and explosive actors explode once it is
    /// reached.
    Ignited = 4,
};

/// Bits of Chemical::mElementFlags.
enum ElementFlag : u8 {
    /// Set while the element is active; set or cleared by Chemical::setElementActiveMaybe.
    ElementFlag_Active = 1 << 0,
    /// Set while the element is immune to the chemical status effects; toggled by
    /// Chemical::setImmune and modelled as chm::Object::setImmune as well.
    ElementFlag_Immune = 1 << 1,
    /// Set while the element energy is suppressed: the element energy and energy density are
    /// cleared and the element level is not updated. Read by ChemicalEnemyRoot::isColorASDepleted,
    /// ChemicalAttack and LastBossThunderAppear.
    ElementFlag_EnergyDisabled = 1 << 2,
    /// Set while the element effect of an equipped weapon is enabled; Weapon::doAttackMaybe
    /// toggles it through Chemical::setElementHitEnabledMaybe.
    ElementFlag_HitEnabled = 1 << 4,
    /// Set while the chemical is disabled; a disabled chemical is not applied to other actors.
    /// Toggled by Chemical::setDisabled.
    ElementFlag_Disabled = 1 << 5,
    /// Set while the element is kept from hitting other actors; toggled by
    /// Chemical::setElementNoHit.
    ElementFlag_NoHit = 1 << 6,
};

/// Bits of Chemical::mElementPowerFlags.
enum ElementPowerFlag : u8 {
    /// Set while the element power is turned off; toggled by Chemical::setElementPowerEnabled and
    /// read by ChemicalEnemyRoot::calc_.
    ElementPowerFlag_PowerOff = 1 << 0,
};

/// Runtime "chemical" (element) data attached to an actor. Only the fields needed so far are
/// named; the rest is padding.
class Chemical {
public:
    /// Returns the chemical object with the given index, or null if there is no such object.
    chm::Object* getStuff(s32 index);
    /// Returns the total number of chemical objects the actor has.
    s32 getNumStuff() const { return mNumStuff + mNumExtraStuff; }
    /// Returns the chemical object with the given name, or null if there is no such object.
    /// The body (0x7100e381dc) has not been decompiled yet; only its signature is known.
    chm::Object* getStuff(const sead::SafeString& name);

    /// The material determines which of the two simulated temperatures to use.
    f32 getTemperature() const;

    /// Wind accumulated for the balloon's lift and horizontal damping calculations.
    const sead::Vector3f& getAccumulatedWindVelocity() const {
        return (mFlags & (1u << 24)) ? sead::Vector3f::zero : mAccumulatedWindVelocity;
    }

    /// Both SwitchWindmill and DirectToWindDirection ignore stored wind when bit 24 is set.
    const sead::Vector3f& getWindForRotation() const {
        return (mFlags & (1u << 24)) ? sead::Vector3f::zero : mWindForRotation;
    }

    /// Starts the ignition of the chemical object: the element is marked as igniting and its
    /// timers and counter are reset, so the chemical simulation burns it on its next update.
    /// The body (0x7100d909a4) has not been decompiled yet; only its signature is known.
    void ignite();

    /// Turns the element on with the given state. The remaining flags record the ignition source
    /// in mFlags: blue_fire corresponds to bit 20 (read by aiNPCChasePlayerBlueFire), fire to
    /// bit 21 and arrow_fire to bit 22 (read by queryIsIgnitionByArrowFire); make_element
    /// generates the chemical element.
    void setElementState(s32 blue_fire, s32 state, bool fire, bool make_element, bool arrow_fire);
    /// Turns the element off again.
    void resetElementState();

    /// Sets the remaining chemical energy back to zero.
    void resetEnergy();

    /// Restores the chemical's default state and releases its sub-objects.
    void reset();

    /// Enables or disables the chemical; a disabled chemical is not applied to other actors.
    void setDisabled(bool disabled);

    /// Enables or disables the element state of the chemical object.
    /// The body (0x7100d91098) has not been decompiled yet; only its signature is known. The same
    /// body is modelled as chm::Object::setElementEnabled in chmObject.h.
    void setElementEnabled(bool enabled);

    /// Enables or disables the element power of the chemical: the element power flag is updated
    /// and the chemical element is simulated again. The body (0x7100d90af4) has not been
    /// decompiled yet; only its signature is known.
    void setElementPowerEnabled(bool enabled);

    /// Sets or clears ElementFlag_HitEnabled. Weapon::doAttackMaybe uses it to turn the element
    /// effect of an equipped weapon on or off while attacking.
    /// The body (0x7100d90e40) has not been decompiled yet; only its signature is known.
    void setElementHitEnabledMaybe(bool enabled);

    /// Sets or clears ElementFlag_Active and resets the element state. Called before
    /// setElementPowerEnabled by the chemical power helpers.
    /// The body (0x7100d90c2c) has not been decompiled yet; only its signature is known.
    void setElementActiveMaybe(bool active);

    /// Sets or clears ElementFlag_Immune. GuardianMini2ndBattleAttack and CommonDamageStatus
    /// toggle it together with setElementActiveMaybe and setElementEnergyDisabled.
    /// The body (0x7100d90cd8) has not been decompiled yet; only its signature is known.
    void setImmune(bool immune);

    /// Sets or clears ElementFlag_EnergyDisabled and zeroes the remaining element energy, its
    /// density and the element level.
    /// The body (0x7100d90d7c) has not been decompiled yet; only its signature is known.
    void setElementEnergyDisabled(bool disabled);

    /// Sets or clears bit 7 of mFlags. CombatActor::preCalc and Weapon::preCalc use it to report
    /// whether the element is currently used for guarding.
    /// The body (0x7100d91158) has not been decompiled yet; only its signature is known.
    void setGuardingMaybe(bool guarding);

    /// Sets or clears ElementFlag_NoHit, the flag that keeps the element from hitting other
    /// actors.
    /// The body (0x7100d90ff0) has not been decompiled yet; only its signature is known.
    void setElementNoHit(bool no_hit);

    /// Energy requested when discharging the chemical after an electric shock (0x7100d945ac).
    f32 getDischargeEnergy() const;

    /// Drains the chemical's energy according to the requested discharge and returns the
    /// resulting energy density. The energy stops at zero; the drain rate is scaled by how
    /// far the current density is below the required voltage.
    f32 updateEnergyDensity(f32 elec_req, f32 vol_req, f32 delta_frame);

    u8 _0[0xc];  // 0x0
    /// Global flags of the chemical. Bit 24 forces the element to not hit other actors; see
    /// ChemicalEnemyRoot::calc_.
    u32 mFlags;  // 0xc

    u8 _10[0x20 - 0x10];  // 0x10
    /// Parameters of the material the element belongs to; its attribute bit flags decide how the
    /// element reacts with other elements.
    chm::SystemConfig::Material* mMaterial;  // 0x20
    u8 _28[0x58 - 0x28];                     // 0x28
    union {
        /// Volume of the chemical object; the electric switch actions use it to turn the object's
        /// energy into the volume-based rates they work with.
        f32 mVolume;  // 0x58
        /// Number of chemical objects of the first pool (ActorChemicals).
        s32 mNumStuff;
    };
    u8 _5c[0x60 - 0x5c];  // 0x5c
    /// The chemical world the object belongs to.
    chm::World* mWorld;   // 0x60
    u32 mElementType;     // 0x68
    u8 _6c[0x80 - 0x6c];  // 0x6c
    /// Number of chemical objects of the second pool (ActorChemicals).
    s32 mNumExtraStuff;   // 0x80
    u8 _84[0xb8 - 0x84];  // 0x84
    /// Chemical status flags. Bit 2 is read by ChemicalStayObjectRoot, bit 4 (0x10) is set while
    /// an element status effect is active; read by hasActiveChemicalStatusEffect and
    /// uking::ai::ExplodeCheck.
    u8 mStatusFlags;  // 0xb8
    /// Bit 1 is read by ChemicalStayObjectRoot and SiteBossFlameBall::isForceDeleteRequested: it
    /// is set while the actor should be removed.
    u8 mVanishFlags;      // 0xb9
    u8 _ba[0xbc - 0xba];  // 0xba
    /// Bit 13 is set while the actor is affected by wind; read by uking::ai::SwitchWindHit.
    u16 mStateFlags;  // 0xbc
    /// Per-element behaviour flags; see ElementFlag.
    u8 mElementFlags;  // 0xbe
    /// Element power flags; see ElementPowerFlag.
    u8 mElementPowerFlags;  // 0xbf
    /// State of the actor's chemical element; see ElementState.
    ElementState mElementState;  // 0xc0
    // Not touched by any other decompiled function yet; reset by the WillBall AI when it enters.
    u8 _c1[0xd8 - 0xc1];                      // 0xc1
    sead::Vector3f mAccumulatedWindVelocity;  // 0xd8
    /// Velocity of the wind that is currently acting on the chemical object.
    sead::Vector3f mWindVelocity;  // 0xe4
    /// Wind vector used by DirectToWindDirection and SwitchWindmill, distinct from mWindVelocity.
    sead::Vector3f mWindForRotation;  // 0xf0
    /// Added to mWindVelocity only, not to mWindForRotation.
    sead::Vector3f mAdditionalWindVelocity;  // 0xfc
    /// Sum of the environment wind and the wind contributed by elements.
    sead::Vector3f mCombinedWindVelocity;  // 0x108
    /// Force carried over between updates using the material's wind_force_remain_rate.
    sead::Vector3f mRetainedWindForce;        // 0x114
    sead::Vector3f mEnvironmentWindVelocity;  // 0x120
    /// A new wind source sets the wind hit flag and updates the stored direction.
    sead::Vector3f mLastWindHitDirection;  // 0x12c
    u32 mLastWindSourceId;                 // 0x138
    /// Successive hits in the same direction increase this blend towards full retention.
    f32 mWindRetentionBoost;  // 0x13c
    /// Force computed from the element reaction vector, separately from the retained wind.
    sead::Vector3f mElementReactionForce;  // 0x140
    f32 mLightningStrikeTimer;     // 0x14c
    u8 _150[0x170 - 0x150];        // 0x150
    /// Gauge value that the UI player's environment gauge is set to.
    u32 mUiPlayerEnvGaugeValue;  // 0x170
    u8 _174[0x180 - 0x174];      // 0x174
    /// Fire resistance level of the element; read by PlayerBase::getFireResistantLevel.
    u8 mFireResistLevel;     // 0x180
    u8 _181[0x190 - 0x181];  // 0x181
    /// Scale of the chemical object; read by ChemicalEnemyRoot::calc_.
    f32 mScale;  // 0x190
    u8 _194[8];  // 0x194
    /// Ratio of the ice element; read by Weapon::syncModelStateFromParent and passed to
    /// Weapon::setModelIceRatio.
    f32 mIceRatio;           // 0x19c
    u8 _1a0[0x1b4 - 0x1a0];  // 0x1a0
    /// Remaining energy of the chemical; drained by the electric switch AI actions.
    f32 mEnergy;  // 0x1b4
    /// Energy density (energy / volume); zero once the energy has been drained completely.
    f32 mEnergyDensity;  // 0x1b8
};

}  // namespace ksys::act
