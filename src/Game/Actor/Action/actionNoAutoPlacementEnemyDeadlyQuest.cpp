#include "Game/Actor/Action/actionNoAutoPlacementEnemyDeadlyQuest.h"

#include "Game/AutoPlacement/AutoPlacementMgr.h"

namespace uking::action {

NoAutoPlacementEnemyDeadlyQuest::NoAutoPlacementEnemyDeadlyQuest(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

NoAutoPlacementEnemyDeadlyQuest::~NoAutoPlacementEnemyDeadlyQuest() = default;

bool NoAutoPlacementEnemyDeadlyQuest::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void NoAutoPlacementEnemyDeadlyQuest::loadParams_() {}

bool NoAutoPlacementEnemyDeadlyQuest::oneShot_() {
    if (auto* mgr = AutoPlacementMgr::instance())
        mgr->changeStopCount(0, true);
    return true;
}

}  // namespace uking::action
