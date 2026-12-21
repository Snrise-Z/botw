#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::res {
class GParamListObjectWeaponCommon;
}

namespace uking::act {

/// Tracks the chemical energy of a weapon that uses it (e.g. the One-Hit Obliterator).
/// Created in Weapon::prepareInit_ when the weapon's WeaponCommon parameters allow its use.
struct WeaponChemicalEnergy {
    /// The weapon actor this chemical energy belongs to.
    /* 0x00 */ ksys::act::Actor* mOwner;
    /// The weapon's "WeaponCommon" parameters (maximum, amount used, recovery rate/interval).
    /* 0x08 */ const ksys::res::GParamListObjectWeaponCommon* mWeaponCommon;
    /// Time until the chemical energy starts recovering again.
    /* 0x10 */ f32 mRecoverTimer;
    /// Remaining chemical energy.
    /* 0x14 */ f32 mEnergy;
    /// State flags: bit 0 is set while the energy is depleted, bit 3 while it is usable. Bits 1
    /// and 4 keep the energy from recovering (see updateChemicalEnergyRecovery); bit 4 is cleared
    /// when the charging action starts.
    /* 0x18 */ u8 mFlags;
    u8 _19[0x07];
};
KSYS_CHECK_SIZE_NX150(WeaponChemicalEnergy, 0x20);

/// Returns the maximum chemical energy of the weapon (from its WeaponCommon parameters).
f32 getChemicalEnergyMax(WeaponChemicalEnergy* chemical_energy);

/// Drains the weapon's chemical energy by the amount given by its WeaponCommon parameters.
void drainChemicalEnergy(WeaponChemicalEnergy* chemical_energy);

/// Consumes the weapon's chemical energy when its special action is used.
/// The body (0x71002ef75c) has not been decompiled yet; only its signature is known.
void consumeChemicalEnergyOnUse(WeaponChemicalEnergy* chemical_energy);

}  // namespace uking::act
