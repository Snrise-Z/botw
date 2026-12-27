#include "Game/Actor/AI/behaviorAnimalUnitIgnoreStickXLimit.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

AnimalUnitIgnoreStickXLimit::AnimalUnitIgnoreStickXLimit(const InitArg& arg) : Behavior(arg) {}

AnimalUnitIgnoreStickXLimit::~AnimalUnitIgnoreStickXLimit() = default;

bool AnimalUnitIgnoreStickXLimit::init_(sead::Heap* heap) {
    return Behavior::init_(heap);
}

void AnimalUnitIgnoreStickXLimit::enter() {
    if (auto* rideable = mActor->getRideableUnchecked())
        rideable->mFlags.setBitOn(8);
}

void AnimalUnitIgnoreStickXLimit::calc() {}

void AnimalUnitIgnoreStickXLimit::leave() {
    if (auto* rideable = mActor->getRideableUnchecked())
        rideable->mFlags.setBitOff(8);
}

void AnimalUnitIgnoreStickXLimit::loadParams() {}

}  // namespace uking::behavior
