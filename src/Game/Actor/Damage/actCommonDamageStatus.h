#pragma once

#include "Game/Actor/Damage/actDamageStatus.h"

namespace uking::act {

class CommonDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(CommonDamageStatus, DamageStatus)
public:
    virtual ~CommonDamageStatus();

    void endStatus(s32 status) override;  // 0x68

    /// Bit flags describing which statuses are currently active.
    u16 mFlags;  // 0x08
    u8 _0a[6];
    void* _10;
    u32 _18;
};

}  // namespace uking::act
