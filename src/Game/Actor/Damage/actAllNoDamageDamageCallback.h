#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A damage callback that turns incoming damage into no damage while it is enabled.
class AllNoDamageDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(AllNoDamageDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    /// Whether the callback nullifies damage. Toggled by the AI that owns it.
    bool mEnabled = true;
    /// Whether damage is always nullified, or only when the attacker meets a condition.
    bool mAlwaysNullify = true;
};
KSYS_CHECK_SIZE_NX150(AllNoDamageDamageCallback, 0x28);

}  // namespace uking::act
