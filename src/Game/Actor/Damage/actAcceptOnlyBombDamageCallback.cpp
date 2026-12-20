#include "Game/Actor/Damage/actAcceptOnlyBombDamageCallback.h"

namespace uking::act {

void AcceptOnlyBombDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                        u32* reaction_type, u32* damage_type, u64 damage_info) {
    if (static_cast<s32>(*damage_type) < 3)
        return;

    // Leave the special damage types (e.g. dying from a specific attribute) alone.
    if (static_cast<s32>(*damage_type) >= 0x1d && mIsThroughDieAttribute)
        return;

    if (!mDamageManager)
        return;

    if (mIsThroughEffectiveDamage &&
        (mDamageManager->checkDamageFlags(1) || static_cast<s32>(*damage_type) == 0x16)) {
        *damage_type = 0x15;
        return;
    }

    // Bomb attacks are accepted as they are.
    if (*reaction_type == 4)
        return;

    *damage_type = 2;
}

}  // namespace uking::act
