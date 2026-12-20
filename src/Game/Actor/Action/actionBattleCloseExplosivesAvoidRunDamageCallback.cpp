#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRunDamageCallback.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRun.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

void BattleCloseExplosivesAvoidRunDamageCallback::call(u32* damage, s32* impulse, u32* min_damage,
                                                       u32* reaction_type, u32* damage_type,
                                                       u64 damage_info) {
    if (*reaction_type != 4)
        return;

    auto* mgr = sead::DynamicCast<uking::act::DamageManagerBase>(mDamageManager);
    if (!mgr)
        return;

    const sead::Vector3f actor_pos = mgr->mActor->getMtx().getTranslation();

    ksys::act::BaseProcLink* source_link = mgr->getDamageSourceProcLink();
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(source_link, &accessor);
    const sead::Vector3f source_pos = accessor.getActorMtx().getTranslation();

    if ((actor_pos - source_pos).length() >= *mAction->mDamageIgnoreDist_s) {
        *damage = 0;
        *impulse = 0;
        *min_damage = 0;
        *reaction_type = 0;
        *damage_type = 0;
    }
}

}  // namespace uking::action
