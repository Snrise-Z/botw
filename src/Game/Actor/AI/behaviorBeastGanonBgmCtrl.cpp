#include "Game/Actor/AI/behaviorBeastGanonBgmCtrl.h"

#include "KingSystem/Sound/sndBgm.h"

namespace uking::behavior {

bool BeastGanonBgmCtrl::init_(sead::Heap*) {
    mLevelProcessed = false;
    return true;
}

void BeastGanonBgmCtrl::loadParams() {
    getS32(&mLevel, "Level");
}

bool BeastGanonBgmCtrl::updateForPreDelete() {
    if (auto* bgm = ksys::snd::getGanonBeastBgm())
        bgm->stop(0.0f);
    return true;
}

}  // namespace uking::behavior
