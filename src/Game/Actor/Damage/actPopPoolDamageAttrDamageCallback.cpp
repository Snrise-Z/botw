#include "Game/Actor/Damage/actPopPoolDamageAttrDamageCallback.h"

#include "Game/Actor/Damage/actDamageMgr.h"

namespace uking::act {

void PopPoolDamageAttrDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                           u32* reaction_type, u32* damage_type, u64 damage_info) {
    const auto* mgr = sead::DynamicCast<DamageMgr>(mDamageManager);
    if (!mgr || mgr->getDamageCause() != 9)
        return;

    if (*damage_type == 5) {
        if (mAttrForSmall != -1)
            *damage_type = u32(mAttrForSmall);
    } else if (mAttrForFinish != -1) {
        *damage_type = u32(mAttrForFinish);
    }
}

}  // namespace uking::act
