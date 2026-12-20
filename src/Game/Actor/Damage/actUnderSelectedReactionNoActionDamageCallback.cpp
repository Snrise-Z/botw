#include "Game/Actor/Damage/actUnderSelectedReactionNoActionDamageCallback.h"

namespace uking::act {

void UnderSelectedReactionNoActionDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                                       u32* reaction_type, u32* damage_type,
                                                       u64 damage_info) {
    const s32 damage_type_value = static_cast<s32>(*damage_type);

    // -1 means the damage type has already been cleared.
    if (damage_type_value == -1)
        return;
    if (damage_type_value >= mReactionId)
        return;

    *damage_type = 2;
}

}  // namespace uking::act
