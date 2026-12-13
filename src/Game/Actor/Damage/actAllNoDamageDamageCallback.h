#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A damage callback that turns incoming damage into no damage while it is enabled.
class AllNoDamageDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(AllNoDamageDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;

    /// Whether the callback nullifies damage. Toggled by the AI that owns it.
    bool mEnabled = true;
    /// Whether damage is always nullified, or only when the attacker meets a condition.
    bool mAlwaysNullify = true;
};
KSYS_CHECK_SIZE_NX150(AllNoDamageDamageCallback, 0x28);

}  // namespace uking::act
