#include "Game/Actor/Action/actionBattleCloseMoveAction.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

BattleCloseMoveAction::BattleCloseMoveAction(const InitArg& arg)
    : AvoidingCloseMoveActionBase(arg) {}

bool BattleCloseMoveAction::init_(sead::Heap* heap) {
    return AvoidingCloseMoveActionBase::init_(heap);
}

void BattleCloseMoveAction::enter_(ksys::act::ai::InlineParamPack* params) {
    AvoidingCloseMoveActionBase::enter_(params);
}

void BattleCloseMoveAction::leave_() {
    AvoidingCloseMoveActionBase::leave_();
}

void BattleCloseMoveAction::calc_() {
    AvoidingCloseMoveActionBase::calc_();
}

ksys::act::AwarenessSource* BattleCloseMoveAction::getNearbyActor(s32 index) const {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return nullptr;

    if (awareness->getSourcePool().getNumSources() <= index)
        return nullptr;

    return awareness->getSourcePool().getSource(index);
}

bool BattleCloseMoveAction::isIgnoredNearbyActor(ksys::act::AwarenessSource* source) const {
    if (ksys::act::isPlayerProfile(&source->getTargetLink()))
        return true;

    return ksys::act::isWeaponProfile(&source->getTargetLink());
}

}  // namespace uking::action
