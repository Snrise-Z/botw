#include "Game/Actor/Damage/actBlowOffDamageCallback.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageMgr.h"

namespace uking::act {

void BlowOffDamageCallback::call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type,
                                 u32* damage_type, u64 damage_info) {
    auto* mgr = sead::DynamicCast<DamageMgr>(mDamageManager);
    if (!mgr)
        return;

    // Bit 0x20 of the damage flags is set when the attack has the blow-off attribute.
    if (!(mgr->mDamageFlags & 0x20))
        return;

    if (*damage_type == 3)
        *damage_type = 0x16;
}

}  // namespace uking::act
