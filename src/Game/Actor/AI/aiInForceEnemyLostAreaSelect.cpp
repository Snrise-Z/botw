#include "Game/Actor/AI/aiInForceEnemyLostAreaSelect.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

InForceEnemyLostAreaSelect::InForceEnemyLostAreaSelect(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

InForceEnemyLostAreaSelect::~InForceEnemyLostAreaSelect() = default;

bool InForceEnemyLostAreaSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool InForceEnemyLostAreaSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool InForceEnemyLostAreaSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void InForceEnemyLostAreaSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);

    // The area state is "inside" while the actor or the player is in a non-auto-placement area.
    const char* child_name = "エリア外";
    if (auto* mgr = AutoPlacementMgr::instance()) {
        if (mgr->isNonAutoPlacement(pos, true) ||
            mgr->isNonAutoPlacement(uking::act::getPlayerPosition(), true))
            child_name = "エリア内";
    }

    changeChild(child_name, params);
}

void InForceEnemyLostAreaSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void InForceEnemyLostAreaSelect::loadParams_() {}

void InForceEnemyLostAreaSelect::calc_() {}

}  // namespace uking::ai
