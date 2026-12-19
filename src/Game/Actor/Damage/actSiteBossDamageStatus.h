#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Damage status used by site bosses. It owns the electric shock effect that plays while the
/// boss is stunned.
class SiteBossDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(SiteBossDamageStatus, DamageStatus)
public:
    /// Fades out the electric shock effect if it is playing.
    /// The body (0x71006ee354) has not been decompiled yet; only its signature is known.
    void stopElectricShockEffect();

private:
    /// The remaining members are not modelled yet.
    /* 0x08 */ u8 _8[0x78 - 0x8];
};
KSYS_CHECK_SIZE_NX150(SiteBossDamageStatus, 0x78);

}  // namespace uking::act
