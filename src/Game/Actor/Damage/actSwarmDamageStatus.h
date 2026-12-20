#pragma once

#include <prim/seadBitFlag.h>

#include "Game/Actor/Damage/actDamageStatus.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Damage status of a swarm. Like EnemyDamageStatus it handles elemental damage, but it can also
/// apply that damage to the individual units the swarm is made of.
/// Only the parts needed by the AI classes have been modelled so far.
class SwarmDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(SwarmDamageStatus, DamageStatus)

private:
    /// The remaining members are not modelled yet.
    /* 0x08 */ u8 _8[0x28 - 0x8];

public:
    /// Set by BeeSwarmRoot::enter_ when the swarm's root AI starts. While bit 0 is set, the status
    /// damage that applies to the swarm is also applied to the units whose unit flags have bit 2
    /// set.
    /* 0x28 */ sead::BitFlag8 mSpreadsStatusDamageToUnits{};

private:
    /* 0x29 */ u8 _29[0x68 - 0x29];
};
KSYS_CHECK_SIZE_NX150(SwarmDamageStatus, 0x68);

}  // namespace uking::act
