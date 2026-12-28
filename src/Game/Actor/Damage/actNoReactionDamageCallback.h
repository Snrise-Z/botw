#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Suppresses the reaction to damage by limiting its damage type.
class NoReactionDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(NoReactionDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;
};
KSYS_CHECK_SIZE_NX150(NoReactionDamageCallback, 0x28);

}  // namespace uking::act
