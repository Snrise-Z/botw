#include "Game/Actor/AI/behaviorHorseSwitchAttRideBehavior.h"

#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/Attention/actAttClient.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

HorseSwitchAttRideBehavior::HorseSwitchAttRideBehavior(const InitArg& arg) : Behavior(arg) {}

HorseSwitchAttRideBehavior::~HorseSwitchAttRideBehavior() = default;

bool HorseSwitchAttRideBehavior::init_(sead::Heap* heap) {
    return true;
}

void HorseSwitchAttRideBehavior::enter() {
    auto* attention = mActor->getAttention();
    if (!attention)
        return;
    auto* ride = attention->getClientByName("Ride");
    if (!ride)
        return;
    if (auto* ride2 = attention->getClientByName("Ride2")) {
        ride->disable();
        ride2->enable();
    }
}

void HorseSwitchAttRideBehavior::calc() {}

void HorseSwitchAttRideBehavior::leave() {
    auto* attention = mActor->getAttention();
    if (!attention)
        return;
    auto* ride = attention->getClientByName("Ride");
    if (!ride)
        return;
    auto* ride2 = attention->getClientByName("Ride2");
    if (ride2 && ride2->isEnabled()) {
        ride2->disable();
        ride->enable();
    }
}

void HorseSwitchAttRideBehavior::loadParams() {}

}  // namespace uking::behavior
