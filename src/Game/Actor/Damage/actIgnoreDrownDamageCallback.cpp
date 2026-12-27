#include "Game/Actor/Damage/actIgnoreDrownDamageCallback.h"

namespace uking::act {

void IgnoreDrownDamageCallback::call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type,
                                     u32* damage_type, u64 damage_info) {
    if (*damage_type == 32) {
        *damage_type = u32(-1);
        *reaction_type = u32(-1);
    }
}

}  // namespace uking::act
