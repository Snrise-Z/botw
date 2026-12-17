#include "Game/Actor/AI/aiHorseRideChaseBattleAttackMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorseRideChaseBattleAttackMove::HorseRideChaseBattleAttackMove(const InitArg& arg)
    : HorseRideChaseBattleMoveBase(arg), mSetGearSender(*mActor), mGearZeroSender(*mActor) {}

HorseRideChaseBattleAttackMove::~HorseRideChaseBattleAttackMove() = default;

bool HorseRideChaseBattleAttackMove::init_(sead::Heap* heap) {
    return HorseRideChaseBattleMoveBase::init_(heap);
}

void HorseRideChaseBattleAttackMove::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideChaseBattleMoveBase::enter_(params);
}

void HorseRideChaseBattleAttackMove::calc_() {
    HorseRideChaseBattleMoveBase::calc_();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("攻撃")) {
            HorseRideChaseBattleAttackMove::changeToDefaultAction();
        } else if (child->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    } else {
        child->isChangeable();
    }
}

void HorseRideChaseBattleAttackMove::leave_() {
    HorseRideChaseBattleMoveBase::leave_();
}

void HorseRideChaseBattleAttackMove::loadParams_() {
    HorseRideChaseBattleMoveBase::loadParams_();
}

void HorseRideChaseBattleAttackMove::changeGear(s32 gear) {
    auto* actor = uking::act::getRideInfoActor(mActor);
    if (!actor)
        return;

    if (gear != 0) {
        mSetGearSender.mGear = gear;
        mSetGearSender.sendMessageToActor(*actor, true);
    } else {
        mGearZeroSender.sendMessageToActor(*actor, true);
    }
}

bool HorseRideChaseBattleAttackMove::isInDefaultAction() const {
    return isCurrentChild("攻撃");
}

void HorseRideChaseBattleAttackMove::changeToDefaultAction() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetCenterPos(mActor), "TargetPos", -1);
    changeChild("攻撃", &pack);
}

}  // namespace uking::ai
