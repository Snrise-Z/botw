#include "Game/Actor/AI/behaviorAwarenessDarkAreaIgnore.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

AwarenessDarkAreaIgnore::AwarenessDarkAreaIgnore(const InitArg& arg) : Behavior(arg) {}

AwarenessDarkAreaIgnore::~AwarenessDarkAreaIgnore() = default;

bool AwarenessDarkAreaIgnore::init_(sead::Heap* heap) {
    return true;
}

void AwarenessDarkAreaIgnore::enter() {
    if (auto* awareness = mActor->getAwareness())
        awareness->mEventFlags |= 8;
}

void AwarenessDarkAreaIgnore::calc() {}

void AwarenessDarkAreaIgnore::leave() {
    if (auto* awareness = mActor->getAwareness())
        awareness->mEventFlags &= ~8;
}

void AwarenessDarkAreaIgnore::loadParams() {}

}  // namespace uking::behavior
