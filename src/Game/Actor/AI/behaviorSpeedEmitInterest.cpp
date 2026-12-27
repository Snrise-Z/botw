#include "Game/Actor/AI/behaviorSpeedEmitInterest.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessSourceHolder.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

SpeedEmitInterest::SpeedEmitInterest(const InitArg& arg) : Behavior(arg) {}

SpeedEmitInterest::~SpeedEmitInterest() = default;

bool SpeedEmitInterest::init_(sead::Heap* heap) {
    return true;
}

void SpeedEmitInterest::enter() {}

void SpeedEmitInterest::calc() {
    if (mActor->getVelocity().length() > *mSpeed)
        mActor->getAwarenessSourceHolder()->emitInterest(*mLevel, *mIsTargetNPC);
}

void SpeedEmitInterest::leave() {}

void SpeedEmitInterest::loadParams() {
    getS32(&mLevel, "Level");
    getF32(&mSpeed, "Speed");
    getBool(&mIsTargetNPC, "IsTargetNPC");
}

}  // namespace uking::behavior
