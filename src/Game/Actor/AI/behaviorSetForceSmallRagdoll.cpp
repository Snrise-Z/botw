#include "Game/Actor/AI/behaviorSetForceSmallRagdoll.h"

#include "Game/Actor/actEnemy.h"

namespace uking::behavior {

SetForceSmallRagdoll::SetForceSmallRagdoll(const InitArg& arg) : Behavior(arg) {}

SetForceSmallRagdoll::~SetForceSmallRagdoll() = default;

bool SetForceSmallRagdoll::init_(sead::Heap*) {
    return true;
}

void SetForceSmallRagdoll::enter() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->setForceSmallRagdoll(true);
}

void SetForceSmallRagdoll::calc() {}

void SetForceSmallRagdoll::leave() {
    if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor))
        enemy->setForceSmallRagdoll(false);
}

void SetForceSmallRagdoll::loadParams() {}

}  // namespace uking::behavior
