#include "Game/Actor/Damage/actNoWeakHitReactionDamageCallback.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"

namespace uking::act {

void NoWeakHitReactionDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                           u32* reaction_type, u32* damage_type, u64 damage_info) {
    auto* mgr = sead::DynamicCast<DamageManagerBase>(mDamageManager);
    if (mgr && mgr->checkDamageFlags(0))
        return;

    if (s32(*damage_type) >= 3)
        *damage_type = 2;
}

}  // namespace uking::act
