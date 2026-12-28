#include "Game/Actor/AI/behaviorDisableForbidJob.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

DisableForbidJob::DisableForbidJob(const InitArg& arg) : Behavior(arg) {}

DisableForbidJob::~DisableForbidJob() = default;

bool DisableForbidJob::init_(sead::Heap*) {
    return true;
}

void DisableForbidJob::enter() {
    mActor->setFlag(ksys::act::Actor::ActorFlag::JobForbiddingDisabled, true);
}

void DisableForbidJob::calc() {}

void DisableForbidJob::leave() {
    mActor->setFlag(ksys::act::Actor::ActorFlag::JobForbiddingDisabled, false);
}

void DisableForbidJob::loadParams() {}

}  // namespace uking::behavior
