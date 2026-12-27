#include "Game/Actor/AI/behaviorOffSmallRagdollReaction.h"

#include "Game/Actor/actDynamicActor.h"

namespace uking::behavior {

OffSmallRagdollReaction::OffSmallRagdollReaction(const InitArg& arg) : Behavior(arg) {}

OffSmallRagdollReaction::~OffSmallRagdollReaction() = default;

bool OffSmallRagdollReaction::init_(sead::Heap*) {
    return true;
}

void OffSmallRagdollReaction::enter() {
    if (auto* actor = sead::DynamicCast<act::DynamicActor>(mActor)) {
        mWasEnabled = actor->isSmallRagdollReactionEnabled();
        if (mWasEnabled)
            actor->setSmallRagdollReactionEnabled(false);
    }
}

void OffSmallRagdollReaction::calc() {}

void OffSmallRagdollReaction::leave() {
    if (auto* actor = sead::DynamicCast<act::DynamicActor>(mActor)) {
        if (mWasEnabled)
            actor->setSmallRagdollReactionEnabled(true);
    }
}

void OffSmallRagdollReaction::loadParams() {}

}  // namespace uking::behavior
