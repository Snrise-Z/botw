#include "Game/Actor/AI/behaviorAnimalCounterFlagOn.h"

namespace uking::behavior {

AnimalCounterFlagOn::AnimalCounterFlagOn(const InitArg& arg) : Behavior(arg) {}

AnimalCounterFlagOn::~AnimalCounterFlagOn() = default;

bool AnimalCounterFlagOn::init_(sead::Heap* heap) {
    return Behavior::init_(heap);
}

void AnimalCounterFlagOn::enter() {
    if (mAnimalEnableCounterFlag)
        *mAnimalEnableCounterFlag = true;
}

void AnimalCounterFlagOn::calc() {}

void AnimalCounterFlagOn::leave() {
    if (mAnimalEnableCounterFlag)
        *mAnimalEnableCounterFlag = false;
}

void AnimalCounterFlagOn::loadParams() {
    getAITreeVariable(&mAnimalEnableCounterFlag, "AnimalEnableCounterFlag");
}

}  // namespace uking::behavior
