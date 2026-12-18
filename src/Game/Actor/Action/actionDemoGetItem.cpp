#include "Game/Actor/Action/actionDemoGetItem.h"

#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

DemoGetItem::DemoGetItem(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoGetItem::~DemoGetItem() = default;

bool DemoGetItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool DemoGetItem::oneShot_() {
    auto* actor = mActor;
    actor->removeFromWorld(false);

    if (auto* attention = actor->getAttention())
        attention->disableAllClients();

    if (auto* xlink = actor->getXLink())
        xlink->sleep(1);

    actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    return true;
}

void DemoGetItem::loadParams_() {}

}  // namespace uking::action
