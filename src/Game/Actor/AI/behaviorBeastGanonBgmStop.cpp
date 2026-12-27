#include "Game/Actor/AI/behaviorBeastGanonBgmStop.h"

#include "KingSystem/Sound/sndBgm.h"

namespace uking::behavior {

BeastGanonBgmStop::BeastGanonBgmStop(const InitArg& arg) : Behavior(arg) {}

BeastGanonBgmStop::~BeastGanonBgmStop() = default;

bool BeastGanonBgmStop::init_(sead::Heap*) {
    return true;
}

void BeastGanonBgmStop::enter() {
    if (auto* bgm = ksys::snd::getGanonBeastBgm())
        bgm->stop(0.0f);
}

void BeastGanonBgmStop::calc() {}

void BeastGanonBgmStop::leave() {}

void BeastGanonBgmStop::loadParams() {}

}  // namespace uking::behavior
