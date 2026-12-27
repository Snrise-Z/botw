#include "Game/Actor/AI/behaviorLynelStandBody.h"

namespace uking::behavior {

LynelStandBody::LynelStandBody(const InitArg& arg) : Behavior(arg) {}

LynelStandBody::~LynelStandBody() = default;

bool LynelStandBody::init_(sead::Heap*) {
    return true;
}

void LynelStandBody::calc() {}

void LynelStandBody::loadParams() {
    getF32(&mStandRatioFB, "StandRatioFB");
    getF32(&mStandRatioLR, "StandRatioLR");
    getAITreeVariable(&mLynelBodyControlUnit, "LynelBodyControlUnit");
}

}  // namespace uking::behavior
