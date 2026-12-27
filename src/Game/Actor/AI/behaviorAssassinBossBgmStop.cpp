#include "Game/Actor/AI/behaviorAssassinBossBgmStop.h"

#include "KingSystem/Sound/sndBgm.h"

namespace uking::behavior {

AssassinBossBgmStop::AssassinBossBgmStop(const InitArg& arg) : Behavior(arg) {}

AssassinBossBgmStop::~AssassinBossBgmStop() = default;

bool AssassinBossBgmStop::init_(sead::Heap*) {
    return true;
}

void AssassinBossBgmStop::enter() {
    if (auto* bgm = ksys::snd::getAssassinSeniorBgm())
        bgm->stopWithTimer();
}

void AssassinBossBgmStop::calc() {}

void AssassinBossBgmStop::leave() {}

void AssassinBossBgmStop::loadParams() {}

}  // namespace uking::behavior
