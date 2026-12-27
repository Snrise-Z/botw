#include "Game/Actor/AI/behaviorAssassinBossBgmOnDelete.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndBgm.h"

namespace uking::behavior {

AssassinBossBgmOnDelete::AssassinBossBgmOnDelete(const InitArg& arg) : Behavior(arg) {}

AssassinBossBgmOnDelete::~AssassinBossBgmOnDelete() = default;

bool AssassinBossBgmOnDelete::init_(sead::Heap*) {
    return true;
}

void AssassinBossBgmOnDelete::enter() {}

void AssassinBossBgmOnDelete::calc() {}

void AssassinBossBgmOnDelete::leave() {
    auto* bgm = ksys::snd::getAssassinSeniorBgm();
    if (bgm && (mActor->isDeletedOrDeleting() || mActor->isSleep() || mActor->isSleepRequested()))
        bgm->stop();
}

void AssassinBossBgmOnDelete::loadParams() {}

}  // namespace uking::behavior
