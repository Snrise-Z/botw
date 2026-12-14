#pragma once

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Damage callback that changes the damage reaction to "blown off" when an actor in a blow-off
/// state is hit by an attack with the blow-off attribute.
class BlowOffDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(BlowOffDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;
};
KSYS_CHECK_SIZE_NX150(BlowOffDamageCallback, 0x28);

}  // namespace uking::act
