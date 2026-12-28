#include "Game/Actor/AI/behaviorForceSealSilentKill.h"

namespace uking::behavior {

ForceSealSilentKill::ForceSealSilentKill(const InitArg& arg) : Behavior(arg) {}

ForceSealSilentKill::~ForceSealSilentKill() = default;

bool ForceSealSilentKill::init_(sead::Heap* heap) {
    return true;
}

void ForceSealSilentKill::enter() {
    ++*mForceSealSilentKillCount;
}

void ForceSealSilentKill::calc() {}

void ForceSealSilentKill::leave() {
    --*mForceSealSilentKillCount;
}

void ForceSealSilentKill::loadParams() {
    getAITreeVariable(&mForceSealSilentKillCount, "ForceSealSilentKillCount");
}

}  // namespace uking::behavior
