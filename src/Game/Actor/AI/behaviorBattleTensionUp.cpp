#include "Game/Actor/AI/behaviorBattleTensionUp.h"

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

BattleTensionUp::BattleTensionUp(const InitArg& arg) : Behavior(arg) {}

void BattleTensionUp::enter() {
    if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::Alive))
        return;
    if (auto* mgr = act::DamageInfoMgr::instance())
        mgr->getBattleTensionMgr().addActor(mActor);
}

void BattleTensionUp::calc() {}

void BattleTensionUp::leave() {
    if (auto* mgr = act::DamageInfoMgr::instance())
        mgr->getBattleTensionMgr().releaseActor(mActor);
}

void BattleTensionUp::loadParams() {}

}  // namespace uking::behavior
