#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A damage callback that strips the actor's defensive reaction (used while it is defenceless).
class DefenselessDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(DefenselessDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;
};
KSYS_CHECK_SIZE_NX150(DefenselessDamageCallback, 0x28);

}  // namespace uking::act
