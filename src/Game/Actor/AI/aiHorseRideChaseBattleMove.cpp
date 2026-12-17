#include "Game/Actor/AI/aiHorseRideChaseBattleMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

HorseRideChaseBattleMove::HorseRideChaseBattleMove(const InitArg& arg)
    : HorseRideChaseBattleMoveBase(arg) {}

HorseRideChaseBattleMove::~HorseRideChaseBattleMove() = default;

bool HorseRideChaseBattleMove::init_(sead::Heap* heap) {
    return HorseRideChaseBattleMoveBase::init_(heap);
}

void HorseRideChaseBattleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideChaseBattleMoveBase::enter_(params);
}

void HorseRideChaseBattleMove::calc_() {
    HorseRideChaseBattleMoveBase::calc_();

    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        HorseRideChaseBattleMove::changeToDefaultAction();
    else
        child->isChangeable();
}

void HorseRideChaseBattleMove::leave_() {
    HorseRideChaseBattleMoveBase::leave_();
}

void HorseRideChaseBattleMove::loadParams_() {
    HorseRideChaseBattleMoveBase::loadParams_();
}

void HorseRideChaseBattleMove::changeToGearOrderChild(s32 gear) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetCenterPos(mActor), "TargetPos", -1);
    pack.addInt(gear, "Gear", -1);
    changeChild("ギア指令", &pack);
}

void HorseRideChaseBattleMove::changeGear(s32 gear) {
    changeToGearOrderChild(gear);
}

bool HorseRideChaseBattleMove::isInDefaultAction() const {
    return isCurrentChild("待機");
}

void HorseRideChaseBattleMove::changeToDefaultAction() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetCenterPos(mActor), "TargetPos", -1);
    changeChild("待機", &pack);
}

}  // namespace uking::ai
