#include "Game/Actor/Action/actionOkAutoPlacementEnemyDeadlyQuest.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"

namespace uking::action {

OkAutoPlacementEnemyDeadlyQuest::OkAutoPlacementEnemyDeadlyQuest(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

OkAutoPlacementEnemyDeadlyQuest::~OkAutoPlacementEnemyDeadlyQuest() = default;

bool OkAutoPlacementEnemyDeadlyQuest::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void OkAutoPlacementEnemyDeadlyQuest::loadParams_() {}

bool OkAutoPlacementEnemyDeadlyQuest::oneShot_() {
    auto* mgr = AutoPlacementMgr::instance();
    if (mgr && (uking::act::isPlayingOneHitObliteratorQuest() || mgr->mStopTimer[0] > 0))
        mgr->changeStopCount(0, false);

    return true;
}

}  // namespace uking::action
