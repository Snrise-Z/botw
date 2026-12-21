#include "Game/Actor/Action/actionForkDynActorNoTargetSelf.h"

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

ForkDynActorNoTargetSelf::ForkDynActorNoTargetSelf(const InitArg& arg)
    : ForkEndByConditionBase(arg) {}

ForkDynActorNoTargetSelf::~ForkDynActorNoTargetSelf() = default;

bool ForkDynActorNoTargetSelf::init_(sead::Heap* heap) {
    return ForkEndByConditionBase::init_(heap);
}

void ForkDynActorNoTargetSelf::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkEndByConditionBase::enter_(params);
}

void ForkDynActorNoTargetSelf::leave_() {
    ForkEndByConditionBase::leave_();
}

void ForkDynActorNoTargetSelf::loadParams_() {
    ForkEndByConditionBase::loadParams_();
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void ForkDynActorNoTargetSelf::calc_() {
    ForkEndByConditionBase::calc_();
}

bool ForkDynActorNoTargetSelf::shouldEnd() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    return uking::act::Enemy::isEnemyTargetActorMaybe(accessor, mActor);
}

}  // namespace uking::action
