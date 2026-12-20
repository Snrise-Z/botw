#include "Game/Actor/Damage/actMiniGolemLiftedDamageCallback.h"

namespace uking::act {

void MiniGolemLiftedDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                         u32* reaction_type, u32* damage_type, u64 damage_info) {
    const s32 state = static_cast<s32>(*damage_type);
    if (state == -1)
        return;

    if (mOwner) {
        const s32 damage_amount = static_cast<s32>(*damage);
        s32 life_value;
        if (s32* life = mOwner->getLife())
            life_value = *life;
        else
            life_value = 1;

        if (state > 0x1b)
            return;
        if (life_value <= damage_amount)
            return;
    } else {
        if (state > 0x1b)
            return;
    }

    *damage_type = 1;
}

}  // namespace uking::act
