#include "Game/Actor/AI/behaviorEnemyGanonBgmStop.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndBgm.h"

namespace uking::behavior {

EnemyGanonBgmStop::EnemyGanonBgmStop(const InitArg& arg) : Behavior(arg) {}

EnemyGanonBgmStop::~EnemyGanonBgmStop() = default;

bool EnemyGanonBgmStop::init_(sead::Heap*) {
    return true;
}

void EnemyGanonBgmStop::enter() {
    mStopRequested = false;
}

void EnemyGanonBgmStop::calc() {
    const auto* life = mActor->getLife();
    if (!life || *life != 0 || mStopRequested)
        return;

    mStopRequested = true;
    if (auto* bgm = ksys::snd::getGanonBgm())
        bgm->stop(1.0f);
}

void EnemyGanonBgmStop::leave() {}

void EnemyGanonBgmStop::loadParams() {}

}  // namespace uking::behavior
