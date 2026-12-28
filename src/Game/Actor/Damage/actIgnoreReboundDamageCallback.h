#pragma once

#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class IgnoreReboundDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(IgnoreReboundDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    /// Bits 0, 1 and 2 allow normal, strong and super rebounds respectively.
    sead::BitFlag8 mEnabledRebounds{};
};
KSYS_CHECK_SIZE_NX150(IgnoreReboundDamageCallback, 0x28);

}  // namespace uking::act
