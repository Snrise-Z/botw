#include "Game/Actor/AI/behaviorHorseSetCollarBehavior.h"

namespace uking::behavior {

HorseSetCollarBehavior::HorseSetCollarBehavior(const InitArg& arg) : Behavior(arg) {}

HorseSetCollarBehavior::~HorseSetCollarBehavior() = default;

bool HorseSetCollarBehavior::init_(sead::Heap* heap) {
    return true;
}

void HorseSetCollarBehavior::calc() {}

void HorseSetCollarBehavior::leave() {}

void HorseSetCollarBehavior::loadParams() {
    getS32(&mHorseShoeFrame, "HorseShoeFrame");
}

}  // namespace uking::behavior
