#include "Game/Actor/Damage/actThroughArrowDamageCallback.h"

namespace uking::act {

void ThroughArrowDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                      u32* reaction_type, u32* damage_type, u64 damage_info) {
    // 3 is the reaction type used by arrows that pierce the target.
    if (*reaction_type != 3)
        return;

    *damage_type = u32(-1);
    *damage = 0;
}

}  // namespace uking::act
