#include "Game/Actor/Action/actionPlayerInAreaAutoEnemyForbidTag.h"

#include "Game/AutoPlacement/AutoPlacementMgr.h"

namespace uking::action {

PlayerInAreaAutoEnemyForbidTag::PlayerInAreaAutoEnemyForbidTag(const InitArg& arg)
    : BasicSignalForbidTag(arg) {}

PlayerInAreaAutoEnemyForbidTag::~PlayerInAreaAutoEnemyForbidTag() = default;

bool PlayerInAreaAutoEnemyForbidTag::init_(sead::Heap* heap) {
    if (!BasicSignalForbidTag::init_(heap))
        return false;

    mForbidApplied = false;
    return true;
}

void PlayerInAreaAutoEnemyForbidTag::enter_(ksys::act::ai::InlineParamPack* params) {
    BasicSignalForbidTag::enter_(params);
}

void PlayerInAreaAutoEnemyForbidTag::leave_() {
    BasicSignalForbidTag::leave_();
    releaseForbid();
}

void PlayerInAreaAutoEnemyForbidTag::loadParams_() {
    BasicSignalForbidTag::loadParams_();
    getMapUnitParam(&mNonAutoPlacementAnimal_m, "NonAutoPlacementAnimal");
    getMapUnitParam(&mNonAutoPlacementBird_m, "NonAutoPlacementBird");
    getMapUnitParam(&mNonAutoPlacementEnemy_m, "NonAutoPlacementEnemy");
    getMapUnitParam(&mNonAutoPlacementFish_m, "NonAutoPlacementFish");
    getMapUnitParam(&mNonAutoPlacementInsect_m, "NonAutoPlacementInsect");
    getMapUnitParam(&mNonAutoPlacementMaterial_m, "NonAutoPlacementMaterial");
    getMapUnitParam(&mNonEnemySearchPlayer_m, "NonEnemySearchPlayer");
}

void PlayerInAreaAutoEnemyForbidTag::calc_() {
    BasicSignalForbidTag::calc_();
}

template <typename F>
void PlayerInAreaAutoEnemyForbidTag::forEachForbiddenCategory(F change) const {
    if (*mNonAutoPlacementAnimal_m)
        change(1);
    if (*mNonAutoPlacementBird_m)
        change(4);
    if (*mNonAutoPlacementEnemy_m)
        change(0);
    if (*mNonAutoPlacementFish_m)
        change(3);
    if (*mNonAutoPlacementInsect_m)
        change(2);
    if (*mNonAutoPlacementMaterial_m)
        change(5);
    if (*mNonEnemySearchPlayer_m)
        change(6);
}

void PlayerInAreaAutoEnemyForbidTag::applyForbid() {
    if (mForbidApplied)
        return;

    if (auto* mgr = AutoPlacementMgr::instance())
        forEachForbiddenCategory([mgr](s32 category) { mgr->changeStopCount(category, true); });

    // Latch the transition even when the placement manager is unavailable.
    mForbidApplied = true;
}

void PlayerInAreaAutoEnemyForbidTag::releaseForbid() {
    if (!mForbidApplied)
        return;

    if (auto* mgr = AutoPlacementMgr::instance())
        forEachForbiddenCategory([mgr](s32 category) { mgr->changeStopCount(category, false); });

    mForbidApplied = false;
}

}  // namespace uking::action
