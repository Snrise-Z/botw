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

    /// Bit flags describing which statuses are currently active.
    /* 0x08 */ u16 mFlags;
    /* 0x0a */ u8 _0a[6];
    /* 0x10 */ void* _10;
    /* 0x18 */ u32 _18;
    /// The remaining members are not modelled yet.
    /* 0x1c */ u8 _1c[0x140 - 0x1c];
};
KSYS_CHECK_SIZE_NX150(CommonDamageStatus, 0x140);

}  // namespace uking::act
