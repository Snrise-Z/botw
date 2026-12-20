#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Damage callback that turns damage types below the configured ReactionID into a plain
/// "no action" damage type.
class UnderSelectedReactionNoActionDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(UnderSelectedReactionNoActionDamageCallback, ksys::act::DamageCallback)

public:
    void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
              u64 damage_info) override;

    /// Damage types below this value are replaced by damage type 2 (no action).
    /* 0x24 */ s32 mReactionId;
};
KSYS_CHECK_SIZE_NX150(UnderSelectedReactionNoActionDamageCallback, 0x28);

}  // namespace uking::act
