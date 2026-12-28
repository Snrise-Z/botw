#include "Game/Actor/Damage/actDefenselessDamageCallback.h"

namespace uking::act {

void DefenselessDamageCallback::call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type,
                                     u32* damage_type, u64 damage_info) {
    switch (*damage_type) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 15:
    case 17:
    case 21:
        *damage_type = 22;
        break;
    }
}

}  // namespace uking::act
