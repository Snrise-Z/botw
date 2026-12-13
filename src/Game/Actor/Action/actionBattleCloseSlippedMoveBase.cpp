#include "Game/Actor/Action/actionBattleCloseSlippedMoveBase.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

BattleCloseSlippedMoveBase::BattleCloseSlippedMoveBase(const InitArg& arg)
    : AvoidingCloseMoveActionWithAcc(arg) {}

BattleCloseSlippedMoveBase::~BattleCloseSlippedMoveBase() = default;

bool BattleCloseSlippedMoveBase::init_(sead::Heap* heap) {
    return AvoidingCloseMoveActionWithAcc::init_(heap);
}

void BattleCloseSlippedMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidingCloseMoveActionWithAcc::enter_(params);
}

void BattleCloseSlippedMoveBase::leave_() {
    AvoidingCloseMoveActionWithAcc::leave_();
}

void BattleCloseSlippedMoveBase::loadParams_() {
    AvoidingCloseMoveActionWithAcc::loadParams_();
}

void BattleCloseSlippedMoveBase::calc_() {
    AvoidingCloseMoveActionWithAcc::calc_();
}

ksys::act::AwarenessSource* BattleCloseSlippedMoveBase::getNearbyActor(s32 index) const {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return nullptr;

    if (awareness->getSourcePool().getNumSources() <= index)
        return nullptr;

    return awareness->getSourcePool().getSource(index);
}

bool BattleCloseSlippedMoveBase::isIgnoredNearbyActor(ksys::act::AwarenessSource* source) const {
    if (ksys::act::isPlayerProfile(&source->getTargetLink()))
        return true;

    return ksys::act::isWeaponProfile(&source->getTargetLink());
}

}  // namespace uking::action
