#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRunDamageCallback.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Action/actionBattleCloseExplosivesAvoidRun.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

void BattleCloseExplosivesAvoidRunDamageCallback::call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5,
                                                       u64 a6) {
    if (*a4 != 4)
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
        *a1 = 0;
        *a2 = 0;
        *a3 = 0;
        *a4 = 0;
        *a5 = 0;
    }
}

}  // namespace uking::action
