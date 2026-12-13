#include "Game/Actor/Damage/actMiniGolemLiftedDamageCallback.h"

namespace uking::act {

void MiniGolemLiftedDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) {
    const s32 state = static_cast<s32>(*a5);
    if (state == -1)
        return;

    if (mOwner) {
        const s32 damage = static_cast<s32>(*a1);
        s32 life_value;
        if (s32* life = mOwner->getLife())
            life_value = *life;
        else
            life_value = 1;

        if (state > 0x1b)
            return;
        if (life_value <= damage)
            return;
    } else {
        if (state > 0x1b)
            return;
    }

    *a5 = 1;
}

}  // namespace uking::act
