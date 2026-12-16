#include "Game/Actor/AI/aiTiredDistSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actWeapon.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

TiredDistSelect::TiredDistSelect(const InitArg& arg) : TargetHomeRangeSelect(arg) {}

TiredDistSelect::~TiredDistSelect() = default;

bool TiredDistSelect::init_(sead::Heap* heap) {
    return TargetHomeRangeSelect::init_(heap);
}

void TiredDistSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetHomeRangeSelect::enter_(params);
}

void TiredDistSelect::leave_() {
    TargetHomeRangeSelect::leave_();
}

void TiredDistSelect::loadParams_() {
    TargetHomeRangeSelect::loadParams_();
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
}

void TiredDistSelect::calc_() {
    TargetHomeRangeSelect::calc_();
}

f32 TiredDistSelect::getRangeThreshold() {
    if (*mTerritoryArea_m <= 0.0f)
        return NewRangeSelect::getRangeThreshold();

    return *mTerritoryArea_m + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
}

// NON_MATCHING: pure codegen difference. The result of the second placement check is normalised
// with a mask and returned directly, while the original normalises it by branching and returns it
// through the same result variable as the first check; the returned value is identical.
bool TiredDistSelect::shouldForceNear() {
    auto* mgr = AutoPlacementMgr::instance();
    if (!mgr)
        return false;

    return mgr->isNonAutoPlacement(mActor->getMtx().getTranslation(), true) ||
           mgr->isNonAutoPlacement(*getEnemyTargetPos(mActor), true);
}

}  // namespace uking::ai
