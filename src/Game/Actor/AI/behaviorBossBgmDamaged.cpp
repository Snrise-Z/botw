#include "Game/Actor/AI/behaviorBossBgmDamaged.h"

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

void BossBgmDamaged::calc() {
    auto* mgr = act::getDamageMgrDerived(mActor);
    if (!mgr)
        return;

    const u32 damage = mgr->getDamage();
    const s32 type = mgr->getDamageType();
    if (s32(damage) < 1 || type < 2)
        return;

    const bool special_hit = mgr->checkDamageFlags(7) || mgr->checkDamageFlags(0) ||
                             mgr->checkDamageFlags(1) || mgr->checkDamageFlags(8) ||
                             mgr->checkDamageFlags(12);
    const auto* life = mActor->getLife();
    const bool dead = life && *life < 1;
    act::DamageInfoMgr::instance()->getBossBgmMgr().setDamageState(mActor, damage, special_hit,
                                                                   dead, *mDieType == 1);
}

void BossBgmDamaged::loadParams() {
    getS32(&mDieType, "DieType");
}

}  // namespace uking::behavior
