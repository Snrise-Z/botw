#include "Game/Actor/AI/behaviorDeleteConnectedCalcChild.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

DeleteConnectedCalcChild::DeleteConnectedCalcChild(const InitArg& arg) : Behavior(arg) {}

DeleteConnectedCalcChild::~DeleteConnectedCalcChild() = default;

bool DeleteConnectedCalcChild::init_(sead::Heap*) {
    return true;
}

void DeleteConnectedCalcChild::enter() {
    using Actor = ksys::act::Actor;
    if (auto* child = sead::DynamicCast<Actor>(mActor->getConnectedCalcChild())) {
        // Don't cancel a pending request to connect a new child.
        mActor->resetConnectedCalcChild(false);
        child->deleteEx(Actor::DeleteType::Normal, Actor::DeleteReason::Normal);
    }
}

void DeleteConnectedCalcChild::calc() {}

void DeleteConnectedCalcChild::leave() {}

void DeleteConnectedCalcChild::loadParams() {}

}  // namespace uking::behavior
