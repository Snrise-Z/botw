#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

class CommonDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(CommonDamageStatus, DamageStatus)
public:
    /// The body (0x71006cef7c) has not been decompiled yet; only its signature is known.
    explicit CommonDamageStatus(ksys::act::Actor* owner);
    virtual ~CommonDamageStatus();

    void endStatus(s32 status) override;  // 0x68

protected:
    virtual bool isOwnerInAir() const;
    virtual bool hasLeftEnvironmentStatusSource() const;
    virtual bool canEndChemicalStatus(s32 status) const;
    virtual bool isStatusTypeDisabled(s32 status) const;

    bool canStartBurn() const;
    f32 getColdWaterDamageIntervalRate() const;
    f32 getHotWaterHealIntervalRate() const;

private:
    enum Status : s32 {
        Burn = 2,
        Freeze = 3,
        PoisonBog = 7,
        ColdWater = 8,
        Lava = 10,
    };

    /// The remaining members are not modelled yet.
    /* 0x1c */ u8 _1c[0x140 - 0x1c];
};
KSYS_CHECK_SIZE_NX150(CommonDamageStatus, 0x140);

}  // namespace uking::act
