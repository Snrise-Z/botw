#include "Game/Actor/AI/behaviorLynelBodyFitToGroundNormal.h"

namespace uking::behavior {

LynelBodyFitToGroundNormal::LynelBodyFitToGroundNormal(const InitArg& arg) : Behavior(arg) {}

LynelBodyFitToGroundNormal::~LynelBodyFitToGroundNormal() = default;

bool LynelBodyFitToGroundNormal::init_(sead::Heap*) {
    return true;
}

void LynelBodyFitToGroundNormal::calc() {}

void LynelBodyFitToGroundNormal::loadParams() {
    getF32(&mCorrectAngleMax, "CorrectAngleMax");
    getAITreeVariable(&mLynelBodyControlUnit, "LynelBodyControlUnit");
}

}  // namespace uking::behavior
