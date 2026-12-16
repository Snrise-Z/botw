#pragma once

#include "Game/Actor/Damage/actCommonDamageStatus.h"

namespace uking::act {

/// Damage status used by the final boss.
/// Only the parts needed by LastBoss are modelled so far.
class LastBossDamageStatus : public CommonDamageStatus {
    SEAD_RTTI_OVERRIDE(LastBossDamageStatus, CommonDamageStatus)
public:
    LastBossDamageStatus() = default;

    /// Stops the electric shock effect currently playing on the boss.
    void stopElectricShockEffect();

    void setElectricShockDisabled(bool disabled) { mElectricShockDisabled = disabled; }

private:
    /// Set once the boss may no longer be shocked by electricity.
    /* 0x1c */ bool mElectricShockDisabled = false;
};

}  // namespace uking::act
