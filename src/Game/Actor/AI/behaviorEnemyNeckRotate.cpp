#include "Game/Actor/AI/behaviorEnemyNeckRotate.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::behavior {

EnemyNeckRotate::EnemyNeckRotate(const InitArg& arg) : NeckControlBase(arg) {}

EnemyNeckRotate::~EnemyNeckRotate() = default;

bool EnemyNeckRotate::init_(sead::Heap* heap) {
    return NeckControlBase::init_(heap);
}

void EnemyNeckRotate::enter() {
    NeckControlBase::enter();
}

void EnemyNeckRotate::calc() {
    NeckControlBase::calc();
}

void EnemyNeckRotate::leave() {
    NeckControlBase::leave();
}

void EnemyNeckRotate::loadParams() {
    NeckControlBase::loadParams();
}

void EnemyNeckRotate::calcLookAtPos(sead::Vector3f* pos) const {
    ksys::act::ActorLinkConstDataAccess target;
    if (ksys::act::acquireActor(uking::ai::getEnemyTargetLinkOrEmpty(mActor), &target))
        pos->set(ksys::act::acc::getPreviousPos2(target));
    else
        pos->set(*uking::ai::getEnemyTargetAttentionPos(mActor));
}

}  // namespace uking::behavior
