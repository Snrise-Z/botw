#include "Game/Actor/Damage/actAppearFromTargetDamageCallback.h"

namespace uking::act {

void AppearFromTargetDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                          u32* reaction_type, u32* damage_type, u64 damage_info) {
    if (*reaction_type != 15)
        return;

    *reaction_type = u32(-1);
    *damage_type = u32(-1);
    *damage = 0;
}

}  // namespace uking::act
