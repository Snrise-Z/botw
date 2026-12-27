#include "Game/Actor/Action/actionAttackASController.h"

namespace uking::action {

AttackASController::AttackASController(ksys::act::ai::ActionBase* owner) : ASController(owner) {}

void AttackASController::loadParams() {
    loadStaticParam(this, &mJustAvoidAngle_s, "JustAvoidAngle");
    loadStaticParam(this, &mJustAvoidBackDist_s, "JustAvoidBackDist");
    loadStaticParam(this, &mJustAvoidSideDist_s, "JustAvoidSideDist");
    loadStaticParam(this, &mIsNoRodAttack_s, "IsNoRodAttack");
    loadStaticParam(this, &mIsNoColRodAttack_s, "IsNoColRodAttack");
    loadStaticParam(this, &mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
    loadStaticParam(this, &mRodAttackDelayTime_s, "RodAttackDelayTime");
    loadWeaponIdxParam();
}

}  // namespace uking::action
