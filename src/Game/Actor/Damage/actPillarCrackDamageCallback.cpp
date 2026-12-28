#include "Game/Actor/Damage/actPillarCrackDamageCallback.h"

#include "Game/Actor/System/actSensorAttackInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

void PillarCrackDamageCallback::call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type,
                                     u32* damage_type, u64 damage_info) {
    if (*damage != 0 || *reaction_type != mDamageType || !mActor)
        return;

    const auto* info = getSensorAttackInfo(mActor, 0);
    if (!info || (mAttackAttrMask & info->mAttackAttr) != mAttackAttrMask)
        return;

    const auto* life = mActor->getLife();
    *damage = life ? u32(*life) : 1;
}

}  // namespace uking::act
