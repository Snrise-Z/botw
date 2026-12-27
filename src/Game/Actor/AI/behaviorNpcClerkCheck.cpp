#include "Game/Actor/AI/behaviorNpcClerkCheck.h"

#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::behavior {

NpcClerkCheck::NpcClerkCheck(const InitArg& arg) : Behavior(arg) {}

bool NpcClerkCheck::init_(sead::Heap*) {
    return true;
}

void NpcClerkCheck::enter() {}

void NpcClerkCheck::calc() {
    auto* actor = mActor;
    ksys::act::ActorLinkConstDataAccess clerk;
    ksys::act::acquireForSaleLinkTarget(&clerk, actor);
    if (clerk.hasProc() && act::accNpcHasCurrentScheduleNode(clerk))
        ksys::act::enableAttClient(actor, "Buy");
    else
        ksys::act::disableAttClient(actor, "Buy");
}

void NpcClerkCheck::leave() {}

void NpcClerkCheck::loadParams() {}

}  // namespace uking::behavior
