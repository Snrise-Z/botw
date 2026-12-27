#include "Game/Actor/AI/behaviorEmitInterest.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

EmitInterest::EmitInterest(const InitArg& arg) : Behavior(arg) {}

EmitInterest::~EmitInterest() = default;

bool EmitInterest::init_(sead::Heap* heap) {
    return true;
}

void EmitInterest::enter() {}

void EmitInterest::calc() {
    if (auto* holder = mActor->getAwarenessSourceHolder())
        holder->emitInterest(*mLevel, *mIsTargetNPC);
}

void EmitInterest::leave() {}

void EmitInterest::loadParams() {
    getS32(&mLevel, "Level");
    getBool(&mIsTargetNPC, "IsTargetNPC");
}

}  // namespace uking::behavior
