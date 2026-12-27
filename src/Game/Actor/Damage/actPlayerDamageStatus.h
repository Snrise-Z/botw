#pragma once

#include "Game/Actor/Damage/actCommonDamageStatus.h"

namespace uking::act {

/// Damage status of the player. Extends the common status with player-specific reactions such as
/// temperature damage.
class PlayerDamageStatus : public CommonDamageStatus {
    SEAD_RTTI_OVERRIDE(PlayerDamageStatus, CommonDamageStatus)
public:
    virtual ~PlayerDamageStatus();

    void endStatus(s32 status) override;  // 0x68
    bool hasTemperatureStatusMaybe() const;

protected:
    bool isOwnerInAir() const override;
    bool hasLeftEnvironmentStatusSource() const override;
    bool canEndChemicalStatus(s32 status) const override;

private:
    enum Status : s32 {
        Heat = 0,
        Cold = 1,
        Shock = 5,
    };
};

}  // namespace uking::act
