#include "Game/Actor/AI/aiAssassinFieldShooterBattle.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

AssassinFieldShooterBattle::AssassinFieldShooterBattle(const InitArg& arg)
    : AssassinShooterBattle(arg) {}

AssassinFieldShooterBattle::~AssassinFieldShooterBattle() = default;

bool AssassinFieldShooterBattle::init_(sead::Heap* heap) {
    return AssassinShooterBattle::init_(heap);
}

void AssassinFieldShooterBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    AssassinShooterBattle::enter_(params);
}

void AssassinFieldShooterBattle::leave_() {
    AssassinShooterBattle::leave_();
}

void AssassinFieldShooterBattle::loadParams_() {
    AssassinShooterBattle::loadParams_();
}

void AssassinFieldShooterBattle::calc_() {
    AssassinShooterBattle::calc_();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        return;

    if (!child->isChangeable())
        return;

    if (!isCurrentChild("待機"))
        return;

    if (!isTargetGroundedOutsideDistRange())
        return;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("転移", &pack);
}

bool AssassinFieldShooterBattle::shouldStartAttack() {
    return isWeaponReadyToShoot() && isCurrentChild("待機");
}

}  // namespace uking::ai
